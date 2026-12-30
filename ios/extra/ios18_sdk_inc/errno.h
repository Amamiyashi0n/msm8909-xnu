#ifndef _ERRNO_H
#define _ERRNO_H
extern int *__error(void);
#define errno (*__error())
#define EDOM   33
#define ERANGE 34
#define EINTR  4
#define ENOENT 2
#define ENOMEM 12
#define EINVAL 22
#endif
