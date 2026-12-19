/* The damage code (pl_dmg.c): the damage, the vital, the gauge and the armour, a throw's hits and
   the knock-back; with pl_dm.c's holds of a thrown player and its falls. */
#ifndef PL_DMG_H
#define PL_DMG_H

#include "pl_work.h"

/* s_pl28 was built against an older prototype with an unsigned amount */
#ifdef PL_GAUGE_ADD_OLD
extern void pl_gauge_add( PLAYER_WORK *pl_w, Uint16 no );
#else
extern void pl_gauge_add( PLAYER_WORK *pl_w, Sint16 no );
#endif
extern void catch_pos_set( PLAYER_WORK *em, PLAYER_WORK *pl_w );
extern void catch_damage( PLAYER_WORK *pl_w );
extern void catch_gauge_add( PLAYER_WORK *pl_w );
extern void pl_damage( PLAYER_WORK *dm_w, PLAYER_WORK *at_w );
extern void catch_em_pos_set0( PLAYER_WORK *em, PLAYER_WORK *pl_w );
extern void vital_add( PLAYER_WORK *pl_w, Sint16 no );
extern void hold_damage( PLAYER_WORK *pl_w, Sint16 no );
extern void dm_blow_move( PLAYER_WORK *pl_w );
extern void dm_blow_char_set( PLAYER_WORK *pl_w );
extern void dm_fall_char_set( PLAYER_WORK *pl_w );
extern void catch_hit_set( PLAYER_WORK *pl_w );
extern void catch_hit_set2( PLAYER_WORK *pl_w );
extern void catch_blow_spd_set( PLAYER_WORK *dm_w );
extern void catch_blow_spd_fix( PLAYER_WORK *dm_w, Uint8 no );
extern void armor_init( PLAYER_WORK *pl_w );
extern void armor_move( PLAYER_WORK *pl_w );
extern void armor_back_move( PLAYER_WORK *pl_w );
extern void dm_ko_shake( PLAYER_WORK *pl_w );
extern void dm_back_move( PLAYER_WORK *pl_w );
extern void catch_em_pos_set1( PLAYER_WORK *em, PLAYER_WORK *pl_w );
extern void vital_add_dmg2( PLAYER_WORK *pl_w, Sint16 no );
extern void armor_set( PLAYER_WORK *pl_w, Sint16 a, Sint8 b, Uint8 c );
extern void pl_rot_ofs_set( PLAYER_WORK *pl_w );
extern void vital_add_dmg( PLAYER_WORK *pl_w, Sint16 no );
extern void def_plus_set( PLAYER_WORK *pl_w, int time, int pow );
extern void atck_plus_set( PLAYER_WORK *pl_w, int time, int b );
extern void dm_ko_self( PLAYER_WORK *pl_w );
extern void back_move_wall( PLAYER_WORK *pl_w );
extern void dm_spd_y_limit( PLAYER_WORK *pl_w );
extern void dm_ko_set( PLAYER_WORK *pl_w );
/* the hit mark of a work struck in its body */
extern void catch_hitmark( PLAYER_WORK *pl_w );

#endif
