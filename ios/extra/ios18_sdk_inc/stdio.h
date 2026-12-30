#ifndef _STDIO_H
#define _STDIO_H
#include <stddef.h>
#include <stdarg.h>
typedef struct ios18_file FILE;
extern FILE *__stdinp;
extern FILE *__stdoutp;
extern FILE *__stderrp;
#define stdin  __stdinp
#define stdout __stdoutp
#define stderr __stderrp
#define EOF (-1)
#define BUFSIZ 1024
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#define _IOFBF 0
#define _IOLBF 1
#define _IONBF 2
#define L_tmpnam 64
FILE *fopen(const char *path, const char *mode);
FILE *freopen(const char *path, const char *mode, FILE *fp);
FILE *tmpfile(void);
char *tmpnam(char *s);
int fclose(FILE *fp);
int fflush(FILE *fp);
int setvbuf(FILE *fp, char *buf, int mode, size_t size);
size_t fread(void *ptr, size_t sz, size_t nm, FILE *fp);
size_t fwrite(const void *ptr, size_t sz, size_t nm, FILE *fp);
int fgetc(FILE *fp);
int getc(FILE *fp);
int getchar(void);
int fputc(int c, FILE *fp);
int putc(int c, FILE *fp);
int putchar(int c);
int ungetc(int c, FILE *fp);
char *fgets(char *buf, int sz, FILE *fp);
int fputs(const char *s, FILE *fp);
int puts(const char *s);
int fseek(FILE *fp, long off, int whence);
long ftell(FILE *fp);
void rewind(FILE *fp);
int feof(FILE *fp);
int ferror(FILE *fp);
void clearerr(FILE *fp);
int fprintf(FILE *fp, const char *fmt, ...);
int printf(const char *fmt, ...);
int sprintf(char *buf, const char *fmt, ...);
int snprintf(char *buf, size_t cap, const char *fmt, ...);
int vfprintf(FILE *fp, const char *fmt, va_list ap);
int vsnprintf(char *buf, size_t cap, const char *fmt, va_list ap);
int sscanf(const char *str, const char *fmt, ...);
int remove(const char *path);
int rename(const char *oldp, const char *newp);
int fscanf(FILE *fp, const char *fmt, ...);
#endif
