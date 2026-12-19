/* burst_ef.h for a module built against the older burst_pos_set, with the number an int. Include
   it in place of burst_ef.h. */
#ifndef BURST_EF_OLD_H
#define BURST_EF_OLD_H

#include "vec.h"

extern void burst_pos_set( VEC3 *pos, int no );

#include "burst_ef.h"	/* the rest of burst_ef.c's */

#endif
