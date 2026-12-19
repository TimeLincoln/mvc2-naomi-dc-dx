/* The animation and palette code every work uses (pl_char.c): a work's animation set and stepped, a
   player's colours found and sent to the palette, and the data unpackers. ef_char_set is in
   ef_char.h and pl_color_set in pl_color.h. */
#ifndef PL_CHAR_H
#define PL_CHAR_H

#include "pl_work.h"

/* pl_char_set and ef_char_set2 take the group and number as bytes. A module built against their
   older prototypes includes pl_char_old.h in place of this header. */
#ifndef PL_CHAR_OLD_H
extern void pl_char_set( PLAYER_WORK *pl_w, Uint8 group, Uint8 no );
extern void ef_char_set2( PLAYER_WORK *ef_w, Uint8 group, Uint8 no, int frame );
#endif
extern Sint8 pl_char_move( PLAYER_WORK *pl_w );
extern Sint8 ef_char_move( PLAYER_WORK *ef_w );
extern Uint16 *get_pl_col_adrs( PLAYER_WORK *pl_w );
extern int lz_unpack( Sint8 *src, int size, Uint8 *dst );
extern void Meltw( Uint16 *s, Uint16 *d );
/* pl_char.c defines it with no an int and col a Uint16 (as pl_color_trans); its callers were built
   against an older prototype with no a Uint16 and col an int */
#ifdef EF_COLOR_SET_NEW
extern void ef_color_set( PLAYER_WORK *pl_w, int no, Uint16 col, int cnt );
#else
extern void ef_color_set( PLAYER_WORK *pl_w, Uint16 no, int col, int cnt );
#endif
extern void pl_color_trans( PLAYER_WORK *pl_w, int no, Uint16 col, int cnt );
#if defined( PL_CHAR_SET2_OLD )	/* as some older modules declared it: all ints, which the caller extends */
extern void pl_char_set2( PLAYER_WORK *pl_w, int group, int no, int frame );
#elif !defined( PL_CHAR_SET2_BYTE )
extern void pl_char_set2( PLAYER_WORK *pl_w, Uint8 group, Sint8 no, int frame );
#endif

#endif
