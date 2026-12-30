#ifndef _SYS_SELECT_H
#define _SYS_SELECT_H
#include <sys/types.h>
#include <sys/time.h>
#define FD_SETSIZE 1024
#define FD_ZERO(s) do { for (int _i=0;_i<32;_i++) (s)->fds_bits[_i]=0; } while(0)
#define FD_SET(f,s) ((s)->fds_bits[(f)/32] |= (1u << ((f)%32)))
#define FD_CLR(f,s) ((s)->fds_bits[(f)/32] &= ~(1u << ((f)%32)))
#define FD_ISSET(f,s) (((s)->fds_bits[(f)/32] & (1u << ((f)%32))) != 0)
int select(int nfds, fd_set *r, fd_set *w, fd_set *e, struct timeval *tv);
#endif
