// Turns the unencrypted disk of an installed Wild OS into one that is being
// encrypted: `format` prepares the header with its keys while the PC runs,
// `begin` puts it on the disk before the system starts. cryptsetup then
// encrypts the rest in the background.
//
// cryptsetup's own command writes the header over the first 16 MB from a
// temporary file, and a power cut in that write loses both. Here every step
// is on disk before the next one starts, and the header stays in DIR (on
// /boot) until it has been read back:
//
//   keys        the header, nothing on the disk has changed
//   header.go   the first 16 MB are safe at the end of the disk, and the
//               header may be partly written: write it again, always whole
//   header.done the header is on the disk, never write it again
#include <errno.h>
#include <fcntl.h>
#include <libcryptsetup.h>
#include <linux/fs.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

enum { START = 16 * 1024 * 1024 };

static int fail(const char *what, int error)
{
    fprintf(stderr, "%s: %s\n", what, strerror(error < 0 ? -error : error));
    return 1;
}

static int syncPath(const char *path)
{
    const int fd = open(path, O_RDONLY | O_CLOEXEC);
    const int r = fd < 0 || fsync(fd) ? -errno : 0;
    if (fd >= 0) {
        close(fd);
    }
    return r;
}

static int moveTo(const char *from, const char *to)
{
    const int r = syncPath(from);
    if (r) {
        return r;
    }
    return rename(from, to) ? -errno : syncPath(".");
}

static int readAll(int fd, char *to, size_t size, off_t at)
{
    for (size_t done = 0; done < size;) {
        const ssize_t n = pread(fd, to + done, size - done, at + (off_t)done);
        if (n <= 0) {
            return n < 0 ? -errno : -EIO;
        }
        done += (size_t)n;
    }
    return 0;
}

static int writeAll(int fd, const char *from, size_t size, off_t at)
{
    for (size_t done = 0; done < size;) {
        const ssize_t n = pwrite(fd, from + done, size - done, at + (off_t)done);
        if (n <= 0) {
            return n < 0 ? -errno : -EIO;
        }
        done += (size_t)n;
    }
    return 0;
}

// Copies the first 16 MB of one file or disk to the start of another and
// reads them back from the disk itself, not from memory.
static int copyStart(const char *from, const char *to, int flags)
{
    char *a = malloc(START), *b = malloc(START);
    const int in = open(from, O_RDONLY | O_CLOEXEC);
    const int out = open(to, O_RDWR | O_CLOEXEC | flags, 0600);
    int r = !a || !b ? -ENOMEM : in < 0 || out < 0 ? -errno : 0;
    if (!r) {
        r = readAll(in, a, START, 0);
    }
    if (!r) {
        r = writeAll(out, a, START, 0);
    }
    if (!r && fsync(out)) {
        r = -errno;
    }
    if (!r) {
        ioctl(out, BLKFLSBUF, 0);
        posix_fadvise(out, 0, START, POSIX_FADV_DONTNEED);
        r = readAll(out, b, START, 0);
    }
    if (!r && memcmp(a, b, START)) {
        r = -EIO;
    }
    if (in >= 0) {
        close(in);
    }
    if (out >= 0) {
        close(out);
    }
    free(a);
    free(b);
    return r;
}

// A line from standard input, without its line break.
static ssize_t readSecret(char *to, size_t size)
{
    if (!fgets(to, (int)size, stdin)) {
        return -1;
    }
    to[strcspn(to, "\n")] = 0;
    return (ssize_t)strlen(to);
}

// Makes the header in a file. The disk is not written to.
static int makeHeader(const char *device, char secrets[3][513])
{
    const int fd = open("keys.new", O_CREAT | O_TRUNC | O_RDWR | O_CLOEXEC, 0600);
    if (fd < 0) {
        return -errno;
    }
    int r = ftruncate(fd, START) || fsync(fd) ? -errno : 0;
    close(fd);
    if (r) {
        return r;
    }
    struct crypt_device *cd = NULL;
    // The disk's end is where the data stops; its sectors decide the size
    // of the ones that are encrypted.
    struct crypt_params_luks2 luks = {.data_device = device, .sector_size = 512};
    r = crypt_init(&cd, "keys.new");
    if (!r) {
        r = crypt_set_data_offset(cd, START / 512);
    }
    if (!r) {
        r = crypt_format(cd, CRYPT_LUKS2, "aes", "xts-plain64", NULL, NULL, 64, &luks);
    }
    for (int i = 0; !r && i < 3; ++i) {
        if (i == 2) {
            // Nothing to slow down for a key nobody could guess.
            const struct crypt_pbkdf_type quick = {.type = CRYPT_KDF_PBKDF2, .hash = "sha512", .iterations = 1000, .flags = CRYPT_PBKDF_NO_BENCHMARK};
            r = crypt_set_pbkdf_type(cd, &quick);
        }
        if (!r) {
            r = crypt_keyslot_add_by_volume_key(cd, i, NULL, 0, secrets[i], strlen(secrets[i]));
            r = r < 0 ? r : 0;
        }
    }
    crypt_free(cd);
    return r;
}

static int format(const char *device)
{
    // The password, the recovery key, and a random key for the job that
    // encrypts the rest in the background: no key can be added or taken away
    // while that runs, so all three are there from the start.
    char secrets[3][513];
    for (int i = 0; i < 3; ++i) {
        if (readSecret(secrets[i], sizeof(secrets[i])) <= 0) {
            return fail("A password or key is missing", EINVAL);
        }
    }
    int r = makeHeader(device, secrets);
    explicit_bzero(secrets, sizeof(secrets));
    if (!r) {
        r = moveTo("keys.new", "keys");
    }
    return r ? fail("Preparing the header", r) : 0;
}

// The first 16 MB go to the end of the disk, in the space the file system
// gave up, and the header takes note of where they are.
static int prepare(const char *device)
{
    char password[513];
    const ssize_t n = readSecret(password, sizeof(password));
    if (n <= 0) {
        return -EPERM;
    }
    int r = copyStart("keys", "header.new", O_CREAT | O_TRUNC);
    if (!r) {
        r = copyStart(device, "start", O_CREAT | O_TRUNC);
    }
    struct crypt_device *cd = NULL;
    if (!r) {
        r = crypt_init_data_device(&cd, "header.new", device);
    }
    if (!r) {
        r = crypt_load(cd, CRYPT_LUKS2, NULL);
    }
    if (!r) {
        const struct crypt_params_luks2 luks = {.sector_size = 512};
        const struct crypt_params_reencrypt params = {
            .mode = CRYPT_REENCRYPT_ENCRYPT,
            .direction = CRYPT_REENCRYPT_BACKWARD,
            .resilience = "datashift",
            .hash = "sha256",
            .data_shift = START / 512,
            .luks2 = &luks,
            .flags = CRYPT_REENCRYPT_INITIALIZE_ONLY | CRYPT_REENCRYPT_MOVE_FIRST_SEGMENT,
        };
        r = crypt_reencrypt_init_by_passphrase(cd, NULL, password, (size_t)n, CRYPT_ANY_SLOT, 0, "aes", "xts-plain64", &params);
        r = r < 0 ? r : 0;
    }
    crypt_free(cd);
    explicit_bzero(password, sizeof(password));
    // The copy at the end of the disk, before anything may write over the
    // original.
    if (!r) {
        r = syncPath(device);
    }
    return r ? r : moveTo("header.new", "header.go");
}

static int begin(const char *device)
{
    if (!access("header.done", F_OK)) {
        return 0;
    }
    if (access("header.go", F_OK)) {
        const int r = prepare(device);
        if (r == -EPERM) {
            return 2;
        }
        if (r) {
            return fail("Preparing the disk", r);
        }
    }
    int r = copyStart("header.go", device, 0);
    if (!r) {
        r = moveTo("header.go", "header.done");
    }
    return r ? fail("Writing the header", r) : 0;
}

int main(int argc, char **argv)
{
    if (argc != 4) {
        fputs("wildos-encrypt-start format|begin DEVICE DIR\n", stderr);
        return 64;
    }
    if (chdir(argv[3])) {
        return fail(argv[3], errno);
    }
    if (!strcmp(argv[1], "format")) {
        return format(argv[2]);
    }
    return strcmp(argv[1], "begin") ? 64 : begin(argv[2]);
}
