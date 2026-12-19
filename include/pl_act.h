/* The player's shared acts (pl_act.c): the returns to standing and jumping that every character's
   moves end in, the checks that start a walk, a jump or an attack from them, throws, landing and
   act_st_set. */
#ifndef PL_ACT_H
#define PL_ACT_H

#include "pl_work.h"

/* a module built against the older pl_act_set includes pl_act_old.h in place of this header */
#ifndef PL_ACT_OLD_H
extern int pl_act_set( PLAYER_WORK *pl_w, Uint8 act );
#endif
extern void act_st_set( PLAYER_WORK *pl_w, Uint8 act );
extern void pl_brake_set( PLAYER_WORK *pl_w );
extern void pl_brake_stop( PLAYER_WORK *pl_w );
extern void pl_stand_ret( PLAYER_WORK *pl_w );
extern Uint8 pl_land_ck( PLAYER_WORK *pl_w );
extern void pl_land_set( PLAYER_WORK *pl_w );
extern void pl_jump_ret( PLAYER_WORK *pl_w );
extern void pl_dir_set( PLAYER_WORK *pl_w );
extern void pl_air_set( PLAYER_WORK *pl_w );
/* the callers saw a Uint16 here, though the routine itself reads an int */
extern void pl_stop_stand_ret( PLAYER_WORK *pl_w );
extern int pl_sp_catch_ck( PLAYER_WORK *pl_w );
extern void pl_jump_ret2( PLAYER_WORK *pl_w );
extern void pl_catch_set( PLAYER_WORK *pl_w, PLAYER_WORK *em );
extern void pl_sp_catch_set( PLAYER_WORK *pl_w, PLAYER_WORK *em_w );
extern Uint8 pl_guard_req_ck( PLAYER_WORK *pl_w );
extern void pl_ef_catch_set( PLAYER_WORK *pl_w, PLAYER_WORK *em_w );
extern void pl_catch_pass( PLAYER_WORK *pl_w, PLAYER_WORK *ew );
extern void pl_sjump_ret( PLAYER_WORK *pl_w );
extern void pl_wait_com_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_land_ck3( PLAYER_WORK *pl_w );
extern Uint8 pl_land_y_ck( PLAYER_WORK *pl_w, Float y );
extern Uint8 pl_turn_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_crouch_ck( PLAYER_WORK *pl_w );
extern void pl_catch_dir_set( PLAYER_WORK *pl_w );
extern void pl_atck_gauge_add( PLAYER_WORK *pl_w );
extern int pl_walk_ck( PLAYER_WORK *pl_w, int now );
extern int pl_cmd_atck_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_jump_ck( PLAYER_WORK *pl_w );
extern int pl_air_jump_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_wall_jump_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_catch_escape( PLAYER_WORK *pl_w );
extern void pl_at_dir_set( PLAYER_WORK *pl_w );
extern PLAYER_WORK *pl_tbl_catch_ck( PLAYER_WORK *pl_w );
extern void pl_delay_hyper_ck( PLAYER_WORK *pl_w );
extern int pl_stand_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_fall_ck( PLAYER_WORK *pl_w );
extern int pl_crouch_end_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_crouch_now_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_guard_req_now_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_guard_dir_ck( PLAYER_WORK *pl_w );
extern void pl_change_in_set( PLAYER_WORK *pl_w );
extern void pl_assist_in_set( PLAYER_WORK *pl_w );

#endif
