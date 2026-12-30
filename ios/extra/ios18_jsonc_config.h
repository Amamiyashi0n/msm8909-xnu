#ifndef JSON_C_CONFIG_H
#define JSON_C_CONFIG_H
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define HAVE_INTTYPES_H 1
#define HAVE_LIMITS_H 1
#define HAVE_STDARG_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_STRINGS_H 1
#define HAVE_STRCASECMP 1
#define HAVE_STRNCASECMP 1
#define HAVE_STRDUP 1
#define HAVE_SNPRINTF 1
#define HAVE_VSNPRINTF 1
#define HAVE_VASPRINTF 1
#define HAVE_UNISTD_H 1
#define HAVE_FCNTL_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_ERRNO_H 1
#define HAVE_STRTOL 1
#define HAVE_STRTOLL 1
#define HAVE_STRTOULL 1
#define HAVE_STRTOD 1
#define HAVE_OPEN 1
#define HAVE_REALLOC 1
#define HAVE_SETLOCALE 1
#define HAVE_LOCALE_H 1
#define HAVE_DECL_INFINITY 1
#define HAVE_DECL_NAN 1
#define HAVE_DECL_ISINF 1
#define HAVE_DECL_ISNAN 1
#define INFINITY (__builtin_inff())
#define NAN (__builtin_nanf(""))
#define isnan(x) __builtin_isnan(x)
#define isinf(x) __builtin_isinf(x)
#define SSIZE_T_MAX ((ssize_t)0x7fffffffffffffffll)
#define SIZEOF_INT 4
#define SIZEOF_LONG 8
#define SIZEOF_LONG_LONG 8
#define SIZEOF_INT64_T 8
#define SIZEOF_SIZE_T 8
#define SIZEOF_SSIZE_T 8
#define JSON_C_HAVE_INTTYPES_H 1
extern int vasprintf(char **ret, const char *fmt, va_list ap);
extern int vprintf(const char *fmt, va_list ap);
extern void *bsearch(const void *key, const void *base, size_t nmemb, size_t size, int (*cmp)(const void *, const void *));
extern long long strtoll(const char *s, char **endp, int base);
extern unsigned long long strtoull(const char *s, char **endp, int base);
#endif
