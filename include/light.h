/* The light (light.c). */
#ifndef LIGHT_H
#define LIGHT_H

#include "vec.h"

extern void light_init( void );	/* the light's set-up */
extern void light_dir_set( VEC3 *dir );	/* the light's direction */
extern void light_amb_set( Float amb );	/* the ambient light */
extern void light_dummy( void );

#endif
