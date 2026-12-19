/* The player's command checks (pl_com.c): dashes and super jumps, the team moves, and the readers
   for motion, charge and button commands. */
#ifndef PL_COM_H
#define PL_COM_H

#include "pl_work.h"

extern Uint8 pl_v_combi_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_assist_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_change_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_vcounter_ck( PLAYER_WORK *pl_w );
extern int pl_snapback_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_chouhatsu_ck( PLAYER_WORK *pl_w, Uint8 no );
extern Uint8 com_nml_ck( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
extern Uint8 com_seq_ck( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
extern Uint8 com_tame_ck( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
extern void com_sw_set( PLAYER_WORK *pl_w, COM_WORK *cw );
extern Uint8 pl_dash_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_sjump_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_air_dash_ck( PLAYER_WORK *pl_w, COM_WORK *cw );
extern int lever_gacha_ck( PLAYER_WORK *pl_w );
extern int sw_renda_ck( PLAYER_WORK *pl_w );
extern int lever_sw_renda_ck( PLAYER_WORK *pl_w );
extern Uint8 pl_air_dash_sw_ck( PLAYER_WORK *pl_w );
extern Uint8 sw_now_ck( PLAYER_WORK *pl_w, Uint16 sw, Uint16 *now, Uint8 no );
extern Uint8 sp_ok_hyper_ck( PLAYER_WORK *pl_w );
extern Uint8 sp_ok_ck( PLAYER_WORK *pl_w );
extern Uint8 com_renda_ck( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
extern Uint8 com_rot_ck( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );	/* turns of the stick */
extern Uint8 sw_on_ck( PLAYER_WORK *pl_w, Uint16 sw, Uint16 *now );
extern Uint8 com_hold_ck( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );	/* a button held and let go */
extern Uint8 pl_sjump_set( PLAYER_WORK *pl_w );
extern Uint8 pl_dash_set( PLAYER_WORK *pl_w );

#endif
