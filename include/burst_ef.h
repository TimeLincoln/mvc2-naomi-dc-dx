/* The bursts of the common code (burst_ef.c). */
#ifndef BURST_EF_H
#define BURST_EF_H

#include "vec.h"
#include "pl_work.h"

/* a module built against the older burst_pos_set (s_pl01, s_pl0b, s_pl14) includes burst_ef_old.h in
   place of this header */
#ifndef BURST_EF_OLD_H
extern void burst_pos_set( VEC3 *pos, Uint8 no );
#endif
extern void burst_none( VEC3 *pos, int no );
extern void burst_set( PLAYER_WORK *pl_w, VEC3 *pos, Uint8 n, Uint16 flags );

#endif
