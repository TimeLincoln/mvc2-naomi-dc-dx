/* The computer's level of play (cpu_level.c). */
#ifndef CPU_LEVEL_H
#define CPU_LEVEL_H

#include "pl_work.h"

typedef struct CPU_LEVEL_WORK {
	Sint16	row ;		/* 00: the row of the level limits, from Sys->cpu_renda_level */
	Sint16	level ;		/* 02: the level, 0 to 31 */
	Sint16	sec ;		/* 04: seconds fought */
	Sint16	frame ;		/* 06: frames left of the second */
	Sint16	sec5 ;		/* 08: seconds, counted to 5 */
	Sint16	step ;		/* 0a: the place in time_tbl */
	Uint8	unk_0c[0x20 - 0x0c] ;
} CPU_LEVEL_WORK ;

extern void cpu_level_init( void );
extern void cpu_level_time( void );
extern void cpu_level_set( void );
extern void cpu_level_hit( void );
extern void cpu_level_down( PLAYER_WORK *pl_w );
extern void cpu_level_perfect( void );

#endif
