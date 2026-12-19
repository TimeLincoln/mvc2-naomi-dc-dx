/* The computer player (em_play.c, em_cmd.c, em_ck.c, em_sub.c and em_script.c): its modes and
   command picks, and its scripts. */
#ifndef EM_PLAY_H
#define EM_PLAY_H

#include "pl_work.h"

extern int em_atck_hit_ck( PLAYER_WORK *pl_w, PLAYER_WORK *em_w, int no );

extern int em_rate_ck( PLAYER_WORK *pl_w, int a, int b );
extern void em_near_set( PLAYER_WORK *pl_w );
extern void em_play( PLAYER_WORK *pl_w );
/* the computer's modes, its command picks and its tests (em_play.c and the modules after it) */
extern int em_guard_ck( PLAYER_WORK *pl_w );
extern void em_round_init( PLAYER_WORK *pl_w );
extern void em_init( PLAYER_WORK *pl_w );
extern void em_cmd_clr( PLAYER_WORK *pl_w );
extern int em_rnd_get( PLAYER_WORK *pl_w, int no );
extern void em_cmd_sel( PLAYER_WORK *pl_w, int no, int kind );
extern void em_answer_sel( PLAYER_WORK *pl_w );
extern int em_mode_set( PLAYER_WORK *pl_w, int no, int lv );
extern int em_mode_clr( PLAYER_WORK *pl_w, int no );
extern int em_act_ck( PLAYER_WORK *pl_w, int no );
extern int em_old_act_ck( PLAYER_WORK *pl_w, int no );
extern int em_lv_ck( PLAYER_WORK *pl_w );
extern int em_atck_kind( PLAYER_WORK *pl_w );
extern PLAYER_WORK *em_atck_near( PLAYER_WORK *pl_w );
extern int em_area_ck( PLAYER_WORK *pl_w, CPU_PRM *area );
extern int em_atck_area_ck( PLAYER_WORK *pl_w, CPU_PRM *area );

/* em_sub: the script helpers */
extern void cmd_read( PLAYER_WORK *pl_w, CPU_SCRIPT *sc, int type );
extern int cmd_act_ck( PLAYER_WORK *pl_w, int no );
extern int cmd_start_ck( PLAYER_WORK *pl_w, int no );
extern int cmd_flag_ck( PLAYER_WORK *pl_w, CPU_SCRIPT *sc );

/* em_script: the script commands */
extern int cmd_start( PLAYER_WORK *pl_w, CPU_SCRIPT *sc );
extern int cmd_move( PLAYER_WORK *pl_w, CPU_SCRIPT *sc );
extern int goto_endif( PLAYER_WORK *pl_w, CPU_SCRIPT *sc );
extern int goto_hiendif( PLAYER_WORK *pl_w, CPU_SCRIPT *sc );

#endif
