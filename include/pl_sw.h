/* The home game's pause, and its training and network rules (pl_sw.c). */
#ifndef PL_SW_H
#define PL_SW_H

#ifdef TARGET_DC
extern void pause_init( void );	/* which sides may pause, by the mode */
extern void training_init( void );	/* the training mode's rules */
extern void net_rule_set( void );	/* the network game's */
extern void net_rule_init( void );
extern void net_pause_set( int flag );	/* the other console holds the game */
extern void net_pause_move( void );
extern void pause_ck( void );	/* a side's start button, or its pad pulled out, holds the fight */
extern void pause_main( void );	/* the pause's menus, each frame the fight is held */
#endif

#endif
