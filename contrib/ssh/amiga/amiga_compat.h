/*
 * amiga_compat.h - included first in every OpenSSH source file for the
 * AmigaOS 3.x build (bebbo's gcc, libnix, libsocket).  It declares what
 * libnix's headers leave out; amiga_compat.c has the code.
 */
#ifndef AMIGA_COMPAT_H
#define AMIGA_COMPAT_H

/* newer libnix headers (newlib style) hide vasprintf(), cfgetospeed() and
 * others unless asked for */
#ifndef _GNU_SOURCE
#define _GNU_SOURCE 1
#endif

#include <sys/types.h>

int wcwidth(wchar_t);
pid_t setsid(void);

/* AmigaDOS names (config_fix.sh keeps libnix's <paths.h> out) */
#define _PATH_DEVNULL	"NIL:"
#define _PATH_TTY	"*"

/* ppoll() on top of poll(): port-amiga-io.c */
#include <signal.h>
#include <poll.h>
#include <time.h>
int ppoll(struct pollfd *, nfds_t, const struct timespec *, const sigset_t *);

/* TIOCGWINSZ on a console: port-amiga-io.c */
int amiga_ioctl(int, unsigned long, ...);
#define ioctl amiga_ioctl

/* the Amiga console's keys as a Unix host knows them: port-amiga-io.c */
#include <unistd.h>		/* read() itself stays declared */
ssize_t amiga_read(int, void *, size_t);
#define read(fd, buf, n) amiga_read(fd, buf, n)

/* O_NONBLOCK on sockets; libnix's fcntl() fails there: port-amiga-io.c */
int amiga_fcntl(int, int, ...);
#define fcntl amiga_fcntl

/* termios: libnix has tcgetattr() and tcsetattr(), port-amiga.c the speeds;
 * not every libnix declares them */
#include <termios.h>
int tcgetattr(int, struct termios *);
int tcsetattr(int, int, const struct termios *);
speed_t cfgetispeed(const struct termios *);
speed_t cfgetospeed(const struct termios *);
int cfsetispeed(struct termios *, speed_t);
int cfsetospeed(struct termios *, speed_t);

/* in libnix and libsocket, not declared by every libnix */
#include <stdarg.h>
int vasprintf(char **, const char *, va_list);
int setgroupent(int);
int nanosleep(const struct timespec *, struct timespec *);
int socketpair(int, int, int, int *);

#endif
