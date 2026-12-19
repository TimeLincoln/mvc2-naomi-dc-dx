/* The combo counter and the score (combo.c). */
#ifndef COMBO_H
#define COMBO_H

#include "pl_data.h"
#include "pl_work.h"

extern void combo_hit( PLAYER_WORK *pl_w, PLAYER_WORK *em_w );
extern void combo_hit2( PLAYER_WORK *dm_w, PLAYER_WORK *ew, HIT_DATA *hd );
extern void combo_dm_clr( PLAYER_WORK *pl_w );
extern void first_atck_catch( PLAYER_WORK *pl_w );
extern void hit_score_add( PLAYER_WORK *pl_w, HIT_DATA *hd );
extern void score_add( PLAYER_WORK *pl_w, Uint32 hi, Uint32 lo );
extern void score_bcd_add( Uint32 *score, Uint32 hi, Uint32 lo );
extern void bonus_add( Uint32 *hi, Uint32 *lo );
extern void vital_bonus( Uint32 *hi, Uint32 *lo );
extern void time_bonus( Uint32 *hi, Uint32 *lo );
extern void no_ko_bonus( Uint32 *hi, Uint32 *lo );
extern void combo_reset( PLAYER_WORK *pl_w );
extern void combo_add( PLAYER_WORK *dm_w, PLAYER_WORK *at_w, Sint16 cnt );
extern void combo_set( PLAYER_WORK *dm_w, PLAYER_WORK *at_w, Sint16 cnt );

#endif
