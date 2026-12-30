#ifndef _CURL_ERRNO_H
#define _CURL_ERRNO_H
extern int *__error(void);
#define errno (*__error())
#define EPERM        1
#define ENOENT       2
#define EINTR        4
#define EIO          5
#define EBADF        9
#define EAGAIN       35
#define EWOULDBLOCK  EAGAIN
#define EINPROGRESS  36
#define EALREADY     37
#define ENOTSOCK     38
#define EAFNOSUPPORT 47
#define EADDRINUSE   48
#define ECONNRESET   54
#define ENOBUFS      55
#define EISCONN      56
#define ENOTCONN     57
#define ETIMEDOUT    60
#define ECONNREFUSED 61
#define EINVAL       22
#define ERANGE       34
#define ENOMEM       12
#define EACCES       13
#define EFAULT       14
#define EPIPE        32
#define ENOSYS       78
#define EOPNOTSUPP   102
#endif
