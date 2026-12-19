/* The vectors and the matrix, laid out as Kamui's, and a distance in the older boards' dots. */
#ifndef VEC_H
#define VEC_H

#include "types.h"

/* a speed or point in the plane */
typedef struct VEC2 {
	Float	x, y;
} VEC2;

/* a point or offset in the stage */
typedef struct VEC3 {
	Float	x, y, z;
} VEC3;

/* a point before its divide by w */
typedef struct VEC4 {
	Float	x, y, z, w;
} VEC4;

/* a 4x4 matrix, laid out as Kamui's */
typedef struct MATRIX {
	Float	m[4][4];
} MATRIX;

/* a distance in the dots of Capcom's older boards (384 across, 224 down), as this screen has it */
#define DOT_X( n )	( ( n ) * 1.6666666f )
#define DOT_Y( n )	( ( n ) * 2.142857f )

#endif
