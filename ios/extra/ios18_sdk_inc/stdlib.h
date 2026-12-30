#ifndef _STDLIB_H
#define _STDLIB_H
#include <stddef.h>
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#define RAND_MAX 2147483647
void *malloc(size_t n);
void *calloc(size_t c, size_t n);
void *realloc(void *p, size_t n);
void free(void *p);
void abort(void);
void exit(int status);
int atexit(void (*fn)(void));
int system(const char *cmd);
char *getenv(const char *name);
int abs(int x);
long labs(long x);
double strtod(const char *s, char **endp);
long strtol(const char *s, char **endp, int base);
unsigned long strtoul(const char *s, char **endp, int base);
int rand(void);
void srand(unsigned int seed);
void qsort(void *b, size_t nm, size_t sz, int (*cmp)(const void *, const void *));
#endif
