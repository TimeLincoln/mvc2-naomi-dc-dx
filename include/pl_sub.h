/* The players' shared routines (pl_sub.c), with those of the small modules that have no header of
   their own. */
#ifndef PL_SUB_H
#define PL_SUB_H

#include "vec.h"
#include "pl_work.h"

extern int pl_far_ck( PLAYER_WORK *pl_w, Float range );
extern int pl_far_xy_ck( PLAYER_WORK *pl_w, Float range_x, Float range_y );
extern void pl_smoke_set( PLAYER_WORK *pl_w );
extern void pl_jump_hit_ck( PLAYER_WORK *pl_w );
extern void pl_sjump_ctrl( PLAYER_WORK *pl_w );
extern void pl_jump_move( PLAYER_WORK *pl_w );
extern void pl_sjump_top_ck( PLAYER_WORK *pl_w );
extern void pl_land_ef_set( PLAYER_WORK *pl_w );
extern void pl_sp_ef_set( PLAYER_WORK *pl_w );
extern void pl_snap_flash( PLAYER_WORK *pl_w, VEC3 *ofs );
/* pl_sub.c defines it with no a Sint8 (as pl_hyper_flash); its callers were built against a
   prototype with no an int */
#ifdef PL_HYPER_START_NEW
extern void pl_hyper_start( PLAYER_WORK *pl_w, VEC3 *ofs, Sint8 no );
#else
extern void pl_hyper_start( PLAYER_WORK *pl_w, VEC3 *ofs, int no );
#endif
extern int pl_be_cnt( PLAYER_WORK *pl_w ) ;
extern void hold_renda_set( PLAYER_WORK *pl_w, Sint16 no );
extern void catch_renda_set( PLAYER_WORK *pl_w, Sint16 no );
extern int hold_renda_ck( PLAYER_WORK *pl_w );
extern int hold_renda_move_ck( PLAYER_WORK *pl_w );
extern int catch_renda_ck( PLAYER_WORK *pl_w );
extern void pl_hyper_flash3( PLAYER_WORK *pl_w, VEC3 *ofs );
extern void pl_sw_set( PLAYER_WORK *pl_w );
extern void pl_frame_jump( PLAYER_WORK *pl_w );
extern void pl_walk_spd_set( PLAYER_WORK *pl_w );
extern void pl_boss_change( int no );
extern void pl_hyper_flash( PLAYER_WORK *pl_w, VEC3 *ofs, Sint8 no );
extern void pl_wall_ck( PLAYER_WORK *pl_w );
extern void pl_smoke_set2( PLAYER_WORK *pl_w, int no );
extern void pl_jump_spd_set( PLAYER_WORK *pl_w );
extern void pl_em_dist_set( PLAYER_WORK *pl_w );
extern void pl_stage_end_ck( PLAYER_WORK *pl_w );
extern void pl_renda_ck( PLAYER_WORK *pl_w );
extern void pl_wall_wide_ck( PLAYER_WORK *pl_w );
extern void pl_step_spd_set( PLAYER_WORK *pl_w );
extern void pl_fall_limit( PLAYER_WORK *pl_w );
extern void pl_change_out( PLAYER_WORK *pl_w );
extern void pl_lever_drift( PLAYER_WORK *pl_w );

/* sprite.c, pl_fly.c, pl_main.c and pl_appear.c */
extern int sprite_tex_set( PLAYER_WORK *w );
extern void pl_fly( PLAYER_WORK *pl_w );
extern void pl_fly_start( PLAYER_WORK *pl_w );
extern void player_move( PLAYER_WORK *pl_w );
extern void pl_appear_set( PLAYER_WORK *pl_w );

#endif
