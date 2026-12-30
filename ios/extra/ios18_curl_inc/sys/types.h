#ifndef _SYS_TYPES_H
#define _SYS_TYPES_H
#include <stddef.h>
#include <stdint.h>
typedef long long off_t;
typedef long ssize_t;
typedef unsigned int socklen_t;
typedef unsigned char sa_family_t;
typedef unsigned short in_port_t;
typedef unsigned int in_addr_t;
typedef int pid_t;
typedef unsigned int mode_t;
typedef unsigned int uid_t;
typedef unsigned int gid_t;
typedef long suseconds_t;
#endif
#ifndef _FD_SET_DEFINED
#define _FD_SET_DEFINED
typedef struct fd_set { unsigned int fds_bits[32]; } fd_set;
#endif
#ifndef FD_SETSIZE
#define FD_SETSIZE 1024
#define FD_ZERO(s) do { for (int _i=0;_i<32;_i++) (s)->fds_bits[_i]=0; } while(0)
#define FD_SET(f,s) ((s)->fds_bits[(f)/32] |= (1u << ((f)%32)))
#define FD_CLR(f,s) ((s)->fds_bits[(f)/32] &= ~(1u << ((f)%32)))
#define FD_ISSET(f,s) (((s)->fds_bits[(f)/32] & (1u << ((f)%32))) != 0)
#endif
