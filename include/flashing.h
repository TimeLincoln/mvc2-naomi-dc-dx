/* The screen's flash (flashing.c). */
#ifndef FLASHING_H
#define FLASHING_H

#include "types.h"

extern void flash_blink_set( void );
extern void flash_white_set( void );
extern void flash_ko_set( void );
extern void flash_long_set( void );
extern void flash_dark_long_set( void );
extern void flash_dark_set( void );
extern void flash_finish_set( void );
extern void flash_ending_set( void );
extern void flash_move( void );
extern Sint32 flash_flag_get( void );

#endif
