/* The screen fade (fade.c), and disp.c's fade_disp, which draws it. */
#ifndef FADE_H
#define FADE_H

#include "types.h"

extern void fade_init( void );
extern void fade_move( void );
extern Uint32 fade_cnt( void );
extern void fade_disp( void );

#define FADE_IN		0	/* fade_set()'s c: the colour clears */
#define FADE_OUT	1	/* the colour covers the screen and stays */
extern void fade_set( int a, int b, int c );

#endif
