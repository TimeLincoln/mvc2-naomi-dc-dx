/* The hit check (hit.c): the frame's check, the works entered for it, and the throws' checks. */
#ifndef HIT_H
#define HIT_H

#include "pl_work.h"

extern void hit_ck0( void );
extern void hit_work_init( void );
extern void hit_work_set( PLAYER_WORK *w );	/* enters a work for this frame's hit check */
extern int box_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, Sint16 at_no, Sint16 dm_no );	/* do two boxes overlap? */
extern PLAYER_WORK *pl_catch_ck( PLAYER_WORK *pl_w );	/* the opponent, if a throw can start */
extern PLAYER_WORK *pl_catch_ck2( PLAYER_WORK *pl_w );	/* the opponent, if a special throw can start */

#endif
