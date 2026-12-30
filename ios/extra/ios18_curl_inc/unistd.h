#ifndef _UNISTD_H
#define _UNISTD_H
#include <sys/types.h>
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2
ssize_t read(int fd, void *buf, size_t n);
ssize_t write(int fd, const void *buf, size_t n);
int close(int fd);
off_t lseek(int fd, off_t off, int whence);
int unlink(const char *path);
int access(const char *path, int mode);
pid_t getpid(void);
uid_t getuid(void);
uid_t geteuid(void);
int gethostname(char *name, size_t len);
unsigned int sleep(unsigned int s);
int usleep(unsigned int us);
#endif
