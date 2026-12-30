#ifndef _SETJMP_H
#define _SETJMP_H
typedef long jmp_buf[32];
int _setjmp(jmp_buf env);
void _longjmp(jmp_buf env, int val);
int setjmp(jmp_buf env);
void longjmp(jmp_buf env, int val);
#endif
