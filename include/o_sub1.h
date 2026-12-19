/* Small routines for the works (o_sub1.c): the random numbers, moving along an angle, whether a
   work is on the screen, and the angle from one point to another. */
#ifndef O_SUB1_H
#define O_SUB1_H

#include "vec.h"
#include "pl_work.h"

/* caldir_pos_256: the angle from one point to another, 0 to 255. A module built against its older
   prototype includes o_sub1_old.h in place of this header. */
#ifndef O_SUB1_OLD_H
extern Uint8 caldir_pos_256( VEC3 *from, VEC3 *to );
#endif
extern Uint32 Rnd( void );
extern void dir_move( PLAYER_WORK *pl_w, Sint16 spd );
extern void dir_spd_move( PLAYER_WORK *pl_w, Sint16 no );
extern int ground_ck( PLAYER_WORK *pl_w );
extern int scr_in_x_ck( PLAYER_WORK *pl_w );
extern int scr_in_y_ck( PLAYER_WORK *pl_w );
extern int scr_in_ck( PLAYER_WORK *pl_w );
extern int scr_top_ck( PLAYER_WORK *pl_w );

#endif
