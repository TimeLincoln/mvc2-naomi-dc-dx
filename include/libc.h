/* What the game uses of the C library and the compiler's own: memset, and fabs on a Float. */
#ifndef LIBC_H
#define LIBC_H

extern void *memset( void *s, int c, unsigned long n );

/* fabs() on a Float, done by the fabs instruction */
#define fabs( x )	_builtin_fabsf( x )

#endif
