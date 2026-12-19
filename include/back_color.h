/* The background colour (back_color.c). */
#ifndef BACK_COLOR_H
#define BACK_COLOR_H

#include "types.h"

extern void back_color_set( Uint32 col );
extern void back_color_set1( Uint32 col0, Uint32 col1 );
extern void back_color_set2( Uint32 col0, Uint32 col1 );
extern void back_color_set3( Uint32 col0, Uint32 col1, Uint32 col2 );
extern void back_color_disp( void );

#endif
