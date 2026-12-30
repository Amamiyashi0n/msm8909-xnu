#ifndef EXPAT_CONFIG_H
#define EXPAT_CONFIG_H
#include <stddef.h>
#define BYTEORDER 1234
#define HAVE_MEMMOVE 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_ARC4RANDOM_BUF 1
#define XML_CONTEXT_BYTES 1024
#define XML_DTD 0
#define XML_NS 1
#define XML_GE 1
#define XML_DEV_URANDOM 0
#ifndef isnan
#define isnan(x) __builtin_isnan(x)
#endif
extern void arc4random_buf(void *buf, size_t n);
#endif
