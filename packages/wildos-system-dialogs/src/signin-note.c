// signin-note: notes that an account has just signed in with its
// fingerprint on the sign-in screen, so the session it starts can have its
// saved passwords opened (wildos-setup's wildos-wallet-keys hands over the
// key it keeps, once, against this note).
//
// A fingerprint types no password, so pam_kwallet has nothing to make the
// wallet's key from. The PIN works the same way: wildos-pin notes a right
// PIN at sign-in in /run/wildos-pin/UID. This is the fingerprint's note,
// in /run/wildos-signin/UID.
//
// The wildos-fingerprint PAM profile runs this with pam_exec straight after
// pam_fprintd, in the line only a recognised finger reaches. It writes
// only when all of these hold, so nothing but a real fingerprint sign-in
// on the sign-in screen can leave a note:
//
// - It runs as root. The sign-in screen's PAM helper does; the lock
//   screen, which runs as the person, never can, and the folder is root's.
// - PAM_SERVICE is "sddm", the sign-in screen. sudo and administrator
//   prompts (polkit-1) run as root too, and are turned away here: a finger
//   at an administrator prompt or in a terminal must never open the wallet
//   key.
// - PAM_TYPE is "auth", and PAM_USER is an ordinary account (uid 1000 or
//   above).
//
// The note holds the seconds since start-up when it was written. The key
// service takes it once and only while it is fresh, so a note left by a
// sign-in that went no further (an expired account) is not there for long.

#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#define NOTES "/run/wildos-signin"

static int name_ok(const char *user)
{
    if (!user || !*user || !strcmp(user, ".") || !strcmp(user, "..") || strlen(user) > 64)
        return 0;
    return strchr(user, '/') == NULL;
}

int main(void)
{
    const char *service = getenv("PAM_SERVICE");
    const char *type = getenv("PAM_TYPE");
    const char *user = getenv("PAM_USER");
    const struct passwd *pw;
    struct timespec now;
    struct stat st;
    char path[64];
    char tmp[80];
    char line[32];
    int fd;
    int len;
    int ok;

    // Quietly: this is not an error for the stack, only nothing to note.
    if (getuid() != 0 || geteuid() != 0)
        return 0;
    if (!service || strcmp(service, "sddm") || !type || strcmp(type, "auth") || !name_ok(user))
        return 0;
    pw = getpwnam(user);
    if (!pw || pw->pw_uid < 1000)
        return 0;

    umask(077);
    if (mkdir(NOTES, 0700) < 0 && errno != EEXIST)
        return 0;
    // Only root's own folder, never something put in its place.
    if (lstat(NOTES, &st) < 0 || !S_ISDIR(st.st_mode) || st.st_uid != 0 || (st.st_mode & 077))
        return 0;
    if (clock_gettime(CLOCK_BOOTTIME, &now) < 0)
        return 0;

    snprintf(path, sizeof path, "%s/%u", NOTES, (unsigned)pw->pw_uid);
    snprintf(tmp, sizeof tmp, "%s.new", path);
    len = snprintf(line, sizeof line, "%lld\n", (long long)now.tv_sec);
    unlink(tmp);
    fd = open(tmp, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0600);
    if (fd < 0)
        return 0;
    ok = write(fd, line, (size_t)len) == len && fsync(fd) == 0;
    close(fd);
    if (!ok || rename(tmp, path) < 0)
        unlink(tmp);
    return 0;
}
