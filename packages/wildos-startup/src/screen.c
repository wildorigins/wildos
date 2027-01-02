/* The screen, through the kernel's framebuffer or the graphics driver itself.
 *
 * At this point of start-up the screen belongs to whichever graphics driver
 * has loaded (the PC's own, at the panel's full size) or, failing that, to
 * the picture the firmware left. Both appear as /dev/fb0. The manager draws
 * into memory and writes each finished frame to it.
 *
 * Written, not mapped: a graphics driver's framebuffer is a copy the driver
 * sends to the screen when told it changed. A write() tells it; changes made
 * through a mapping are only noticed by some drivers.
 *
 * NVIDIA's own driver gives no framebuffer (its console crashes the kernel,
 * so Wild OS turns it off), and the firmware's picture can be the wrong
 * shape: an RTX 3090 offers a 3840x1080 screen nothing wider than 1024x768,
 * which the screen stretches. When /dev/fb0 is only the firmware's picture
 * and a graphics driver is there, the manager sets the screen's own mode
 * through the driver instead and draws into a buffer of that size.
 *
 * Two monitors of different sizes share one /dev/fb0, which then reports the
 * smaller one's size: on the larger the menu filled only a corner (#986). The
 * manager sets every screen itself there too, each with a buffer of its own.
 * The menu is drawn at the largest one's size and scaled to the others.
 *
 * A monitor goes dark for a second or more when its mode has just changed,
 * while it finds the new picture, and the countdown must not run down
 * unseen (#348). The screen says when its picture can be counted on to show
 * (sm_screen_ready_at); the countdown starts from then.
 */
#include "sm.h"

#include <dirent.h>
#include <drm/drm.h>
#include <drm/drm_mode.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/fb.h>
#include <linux/kd.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

/* How long a monitor can take to show a picture after its mode changed.
 * External monitors often need two seconds or more, and some HDMI ones
 * nearer three. Built-in panels show it at once. */
#define SETTLE 3.0

#define MAX_OUTPUTS 4

/* One monitor the manager lights itself. */
struct output {
    unsigned w, h;
    unsigned char *map;
    uint64_t map_size;
    uint32_t pitch, handle, fb_id, crtc;
};

struct sm_screen {
    int fd, tty;
    unsigned w, h;
    cairo_surface_t *surface;
    /* /dev/fb0 */
    unsigned char *frame;
    size_t frame_size;
    struct fb_var_screeninfo var;
    struct fb_fix_screeninfo fix;
    /* The graphics driver's own screen. */
    bool kms;
    struct output outputs[MAX_OUTPUTS];
    int n_outputs;
    /* CLOCK_MONOTONIC seconds from when the picture is surely on screen. */
    double ready_at;
};

static double clock_now(clockid_t id)
{
    struct timespec t;
    clock_gettime(id, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
}

static bool built_in(uint32_t type)
{
    return type == DRM_MODE_CONNECTOR_eDP || type == DRM_MODE_CONNECTOR_LVDS
        || type == DRM_MODE_CONNECTOR_DSI;
}

static int xioctl(int fd, unsigned long req, void *arg)
{
    int r;
    do
        r = ioctl(fd, req, arg);
    while (r < 0 && (errno == EINTR || errno == EAGAIN));
    return r;
}

static void tty_graphics(struct sm_screen *s)
{
    /* Graphics mode keeps the text console from writing over the picture. */
    s->tty = open("/dev/tty0", O_RDWR | O_CLOEXEC);
    if (s->tty >= 0)
        ioctl(s->tty, KDSETMODE, KD_GRAPHICS);
}

static bool crtc_taken(const struct sm_screen *s, uint32_t crtc)
{
    for (int i = 0; i < s->n_outputs; i++)
        if (s->outputs[i].crtc == crtc)
            return true;
    return false;
}

/* Every connected screen on this card, in its preferred mode, each on a CRTC
 * that can drive it. Two passes for each list: count, then fetch. */
static bool kms_setup(struct sm_screen *s, int fd)
{
    struct drm_mode_card_res res = {0};
    if (xioctl(fd, DRM_IOCTL_MODE_GETRESOURCES, &res) || !res.count_connectors || !res.count_crtcs)
        return false;
    uint32_t *conns = calloc(res.count_connectors, sizeof *conns);
    uint32_t *crtcs = calloc(res.count_crtcs, sizeof *crtcs);
    uint32_t *encs = calloc(res.count_encoders ? res.count_encoders : 1, sizeof *encs);
    res.connector_id_ptr = (uintptr_t)conns;
    res.crtc_id_ptr = (uintptr_t)crtcs;
    res.encoder_id_ptr = (uintptr_t)encs;
    res.count_fbs = 0;
    if (xioctl(fd, DRM_IOCTL_MODE_GETRESOURCES, &res))
        goto out;

    for (uint32_t i = 0; i < res.count_connectors && s->n_outputs < MAX_OUTPUTS; i++) {
        struct drm_mode_get_connector c = {.connector_id = conns[i]};
        if (xioctl(fd, DRM_IOCTL_MODE_GETCONNECTOR, &c) || c.connection != 1 || !c.count_modes)
            continue;
        uint32_t nmodes = c.count_modes, nencs = c.count_encoders;
        struct drm_mode_modeinfo *modes = calloc(nmodes, sizeof *modes);
        uint32_t *cencs = calloc(nencs ? nencs : 1, sizeof *cencs);
        c.modes_ptr = (uintptr_t)modes;
        c.encoders_ptr = (uintptr_t)cencs;
        c.count_props = 0;
        c.props_ptr = c.prop_values_ptr = 0;
        if (xioctl(fd, DRM_IOCTL_MODE_GETCONNECTOR, &c) || !c.count_modes) {
            free(modes);
            free(cencs);
            continue;
        }
        nmodes = c.count_modes < nmodes ? c.count_modes : nmodes;
        nencs = c.count_encoders < nencs ? c.count_encoders : nencs;
        struct drm_mode_modeinfo *mode = &modes[0];
        for (uint32_t m = 0; m < nmodes; m++)
            if (modes[m].type & DRM_MODE_TYPE_PREFERRED) {
                mode = &modes[m];
                break;
            }

        /* The CRTC already lighting this screen, else any free one its
         * encoders can use. */
        uint32_t crtc = 0;
        for (uint32_t e = 0; e < nencs && !crtc; e++) {
            struct drm_mode_get_encoder enc = {.encoder_id = cencs[e]};
            if (xioctl(fd, DRM_IOCTL_MODE_GETENCODER, &enc))
                continue;
            if (enc.encoder_id == c.encoder_id && enc.crtc_id && !crtc_taken(s, enc.crtc_id))
                crtc = enc.crtc_id;
        }
        for (uint32_t e = 0; e < nencs && !crtc; e++) {
            struct drm_mode_get_encoder enc = {.encoder_id = cencs[e]};
            if (xioctl(fd, DRM_IOCTL_MODE_GETENCODER, &enc))
                continue;
            for (uint32_t k = 0; k < res.count_crtcs && !crtc; k++)
                if (enc.possible_crtcs & (1u << k) && !crtc_taken(s, crtcs[k]))
                    crtc = crtcs[k];
        }

        if (crtc) {
            bool ok = false;
            struct drm_mode_create_dumb dumb = {.width = mode->hdisplay, .height = mode->vdisplay,
                                                .bpp = 32};
            if (!xioctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &dumb)) {
                struct drm_mode_fb_cmd fb = {.width = dumb.width, .height = dumb.height,
                                             .pitch = dumb.pitch, .bpp = 32, .depth = 24,
                                             .handle = dumb.handle};
                struct drm_mode_map_dumb map = {.handle = dumb.handle};
                void *p = MAP_FAILED;
                if (!xioctl(fd, DRM_IOCTL_MODE_ADDFB, &fb)
                    && !xioctl(fd, DRM_IOCTL_MODE_MAP_DUMB, &map))
                    p = mmap(NULL, dumb.size, PROT_READ | PROT_WRITE, MAP_SHARED, fd,
                             (off_t)map.offset);
                if (p != MAP_FAILED) {
                    memset(p, 0, dumb.size);
                    /* Already showing this mode, the driver only swaps the
                     * picture and the monitor carries on; otherwise it has
                     * to find the new mode first. */
                    struct drm_mode_crtc was = {.crtc_id = crtc};
                    bool same = !xioctl(fd, DRM_IOCTL_MODE_GETCRTC, &was) && was.mode_valid
                             && was.mode.hdisplay == mode->hdisplay
                             && was.mode.vdisplay == mode->vdisplay
                             && was.mode.clock == mode->clock;
                    struct drm_mode_crtc set = {.crtc_id = crtc, .fb_id = fb.fb_id,
                                                .set_connectors_ptr = (uintptr_t)&conns[i],
                                                .count_connectors = 1, .mode = *mode,
                                                .mode_valid = 1};
                    if (!xioctl(fd, DRM_IOCTL_MODE_SETCRTC, &set)) {
                        s->outputs[s->n_outputs++] = (struct output){
                            .w = mode->hdisplay, .h = mode->vdisplay, .map = p,
                            .map_size = dumb.size, .pitch = dumb.pitch,
                            .handle = dumb.handle, .fb_id = fb.fb_id, .crtc = crtc};
                        if (mode->hdisplay * mode->vdisplay > s->w * s->h) {
                            s->w = mode->hdisplay;
                            s->h = mode->vdisplay;
                        }
                        if (!same && !built_in(c.connector_type))
                            s->ready_at = clock_now(CLOCK_MONOTONIC) + SETTLE;
                        ok = true;
                    } else {
                        munmap(p, dumb.size);
                    }
                }
                if (!ok) {
                    if (fb.fb_id)
                        xioctl(fd, DRM_IOCTL_MODE_RMFB, &fb.fb_id);
                    struct drm_mode_destroy_dumb d = {.handle = dumb.handle};
                    xioctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &d);
                }
            }
        }
        free(modes);
        free(cencs);
    }
out:
    free(conns);
    free(crtcs);
    free(encs);
    return s->n_outputs > 0;
}

/* A card that is a graphics driver's own (not simpledrm's copy of the
 * firmware's picture), with a screen connected. */
static bool kms_open(struct sm_screen *s)
{
    for (int tries = 0; tries < 10; tries++) {
        for (int n = 0; n < 8; n++) {
            char path[32];
            snprintf(path, sizeof path, "/dev/dri/card%d", n);
            int fd = open(path, O_RDWR | O_CLOEXEC);
            if (fd < 0)
                continue;
            char name[64] = "";
            struct drm_version v = {.name = name, .name_len = sizeof name - 1};
            struct drm_get_cap cap = {.capability = DRM_CAP_DUMB_BUFFER};
            if (!xioctl(fd, DRM_IOCTL_VERSION, &v) && strcmp(name, "simpledrm")
                && !xioctl(fd, DRM_IOCTL_GET_CAP, &cap) && cap.value
                && kms_setup(s, fd)) {
                s->fd = fd;
                s->kms = true;
                fprintf(stderr, "screen: %s %ux%u, %d set by the manager\n", name, s->w, s->h,
                        s->n_outputs);
                return true;
            }
            close(fd);
        }
        usleep(100000);
    }
    return false;
}

/* The picture the firmware left, which is all /dev/fb0 is when no driver
 * that gives one has loaded. */
static bool fb_is_firmware(const char *id)
{
    return !strcmp(id, "EFI VGA") || !strcmp(id, "VESA VGA") || !strncmp(id, "simple", 6);
}

/* Monitors of different sizes behind one /dev/fb0: what every one of them
 * shows is smaller than the picture, which is as wide as the widest. */
static bool fb_is_shared(const struct fb_var_screeninfo *var)
{
    return var->xres_virtual > var->xres;
}

/* A graphics driver's own /dev/fb0 sets the screen's mode as it registers,
 * which is when devtmpfs made the device node. Only external monitors are
 * slow to follow. */
static double fb_ready_at(void)
{
    struct stat st;
    if (stat("/dev/fb0", &st))
        return 0;
    bool external = false;
    char path[300], state[16];
    for (int card = 0; card < 8 && !external; card++) {
        char dir[64];
        snprintf(dir, sizeof dir, "/sys/class/drm/card%d", card);
        DIR *d = opendir(dir);
        if (!d)
            continue;
        for (struct dirent *e; (e = readdir(d)) && !external;) {
            if (strncmp(e->d_name, "card", 4) || !strchr(e->d_name, '-'))
                continue;
            const char *name = strchr(e->d_name, '-') + 1;
            if (!strncmp(name, "eDP", 3) || !strncmp(name, "LVDS", 4) || !strncmp(name, "DSI", 3)
                || !strncmp(name, "Unknown", 7) || !strncmp(name, "Virtual", 7))
                continue;
            snprintf(path, sizeof path, "%s/%s/status", dir, e->d_name);
            FILE *f = fopen(path, "r");
            if (f) {
                external = fgets(state, sizeof state, f) && !strncmp(state, "connected", 9);
                fclose(f);
            }
        }
        closedir(d);
    }
    if (!external)
        return 0;
    double made = (double)st.st_ctim.tv_sec + (double)st.st_ctim.tv_nsec / 1e9;
    double left = made + SETTLE - clock_now(CLOCK_REALTIME);
    if (left <= 0 || left > SETTLE)
        return 0;
    return clock_now(CLOCK_MONOTONIC) + left;
}

static bool fb_open(struct sm_screen *s)
{
    /* The driver's screen can register a moment after the driver does. */
    for (int tries = 0; tries < 30 && s->fd < 0; tries++) {
        s->fd = open("/dev/fb0", O_RDWR | O_CLOEXEC);
        if (s->fd < 0)
            usleep(100000);
    }
    if (s->fd < 0 || ioctl(s->fd, FBIOGET_VSCREENINFO, &s->var)
        || ioctl(s->fd, FBIOGET_FSCREENINFO, &s->fix)
        || (s->var.bits_per_pixel != 32 && s->var.bits_per_pixel != 16)) {
        if (s->fd >= 0)
            close(s->fd);
        s->fd = -1;
        return false;
    }
    return true;
}

struct sm_screen *sm_screen_open(void)
{
    struct sm_screen *s = calloc(1, sizeof *s);
    s->fd = -1;
    s->tty = -1;
    bool fb = fb_open(s);
    if ((!fb || fb_is_firmware(s->fix.id) || fb_is_shared(&s->var)) && access("/dev/dri", F_OK) == 0) {
        int fb_fd = s->fd;
        s->fd = -1;
        if (kms_open(s)) {
            if (fb_fd >= 0)
                close(fb_fd);
            tty_graphics(s);
            s->surface = cairo_image_surface_create(CAIRO_FORMAT_RGB24, (int)s->w, (int)s->h);
            return s;
        }
        s->fd = fb_fd;
    }
    if (!fb) {
        free(s);
        return NULL;
    }
    s->w = s->var.xres;
    s->h = s->var.yres;
    /* The firmware's picture has been up since before GRUB. */
    if (!fb_is_firmware(s->fix.id))
        s->ready_at = fb_ready_at();
    s->frame_size = (size_t)s->fix.line_length * s->var.yres;
    s->frame = calloc(1, s->frame_size);
    /* In the start-up log, for telling which screen a report is about. */
    fprintf(stderr, "screen: %s %ux%u, %u bits\n", s->fix.id, s->var.xres, s->var.yres,
            s->var.bits_per_pixel);
    tty_graphics(s);
    s->surface = cairo_image_surface_create(CAIRO_FORMAT_RGB24, (int)s->w, (int)s->h);
    return s;
}

double sm_screen_ready_at(const struct sm_screen *s)
{
    return s->ready_at;
}

cairo_surface_t *sm_screen_surface(struct sm_screen *s)
{
    return s->surface;
}

/* The whole menu, as large as fits, in the middle. */
static void scale_to(struct sm_screen *s, struct output *o)
{
    cairo_surface_t *to = cairo_image_surface_create_for_data(o->map, CAIRO_FORMAT_RGB24, (int)o->w,
                                                              (int)o->h, (int)o->pitch);
    double k = (double)o->w / s->w < (double)o->h / s->h ? (double)o->w / s->w : (double)o->h / s->h;
    cairo_t *cr = cairo_create(to);
    cairo_translate(cr, (o->w - s->w * k) / 2, (o->h - s->h * k) / 2);
    cairo_scale(cr, k, k);
    cairo_set_source_surface(cr, s->surface, 0, 0);
    cairo_pattern_set_filter(cairo_get_source(cr), CAIRO_FILTER_BILINEAR);
    cairo_set_operator(cr, CAIRO_OPERATOR_SOURCE);
    cairo_rectangle(cr, 0, 0, s->w, s->h);
    cairo_fill(cr);
    cairo_destroy(cr);
    cairo_surface_finish(to);
    cairo_surface_destroy(to);
}

static void kms_present(struct sm_screen *s, const unsigned char *src, int stride)
{
    for (int i = 0; i < s->n_outputs; i++) {
        struct output *o = &s->outputs[i];
        if (o->w == s->w && o->h == s->h) {
            for (unsigned y = 0; y < s->h; y++)
                memcpy(o->map + (size_t)y * o->pitch, src + (size_t)y * stride, (size_t)s->w * 4);
        } else {
            scale_to(s, o);
        }
        /* Drivers that keep a copy of the buffer are told it changed; the
         * rest show it as it is and refuse the call. */
        struct drm_mode_fb_dirty_cmd dirty = {.fb_id = o->fb_id};
        xioctl(s->fd, DRM_IOCTL_MODE_DIRTYFB, &dirty);
    }
}

void sm_screen_present(struct sm_screen *s)
{
    cairo_surface_flush(s->surface);
    const unsigned char *src = cairo_image_surface_get_data(s->surface);
    int stride = cairo_image_surface_get_stride(s->surface);
    if (s->kms) {
        kms_present(s, src, stride);
        return;
    }
    unsigned char *dst = s->frame;
    bool same = s->var.bits_per_pixel == 32 && s->var.red.offset == 16 && s->var.blue.offset == 0;
    for (unsigned y = 0; y < s->var.yres; y++) {
        const uint32_t *in = (const uint32_t *)(src + (size_t)y * stride);
        unsigned char *row = dst + (size_t)y * s->fix.line_length
                           + (size_t)s->var.xoffset * (s->var.bits_per_pixel / 8);
        if (same) {
            memcpy(row, in, (size_t)s->var.xres * 4);
        } else if (s->var.bits_per_pixel == 32) {
            uint32_t *out = (uint32_t *)row;
            for (unsigned x = 0; x < s->var.xres; x++)
                out[x] = ((in[x] >> 16 & 255) << s->var.red.offset)
                       | ((in[x] >> 8 & 255) << s->var.green.offset)
                       | ((in[x] & 255) << s->var.blue.offset);
        } else {
            uint16_t *out = (uint16_t *)row;
            for (unsigned x = 0; x < s->var.xres; x++)
                out[x] = (uint16_t)(((in[x] >> 19 & 31) << 11) | ((in[x] >> 10 & 63) << 5)
                                    | (in[x] >> 3 & 31));
        }
    }
    off_t at = (off_t)s->var.yoffset * s->fix.line_length;
    for (size_t done = 0; done < s->frame_size;) {
        ssize_t n = pwrite(s->fd, s->frame + done, s->frame_size - done, at + (off_t)done);
        if (n <= 0)
            break;
        done += (size_t)n;
    }
}

/* `text` hands the screen back to the text console; without it the last
 * frame stays up for the boot screen to take over from. The driver's
 * screen goes dark when the manager lets go of it, until the boot screen
 * sets its own. */
void sm_screen_close(struct sm_screen *s, bool text)
{
    cairo_surface_destroy(s->surface);
    free(s->frame);
    for (int i = 0; i < s->n_outputs; i++) {
        struct output *o = &s->outputs[i];
        munmap(o->map, o->map_size);
        xioctl(s->fd, DRM_IOCTL_MODE_RMFB, &o->fb_id);
        struct drm_mode_destroy_dumb d = {.handle = o->handle};
        xioctl(s->fd, DRM_IOCTL_MODE_DESTROY_DUMB, &d);
    }
    if (s->tty >= 0) {
        if (text)
            ioctl(s->tty, KDSETMODE, KD_TEXT);
        close(s->tty);
    }
    close(s->fd);
    free(s);
}
