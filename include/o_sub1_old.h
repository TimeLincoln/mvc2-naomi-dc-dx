/* o_sub1.h for a module built against the older caldir_pos_256, which returned an int. Include it in
   place of o_sub1.h. */
#ifndef O_SUB1_OLD_H
#define O_SUB1_OLD_H

#include "vec.h"

extern int caldir_pos_256( VEC3 *from, VEC3 *to );

#include "o_sub1.h"	/* the rest of o_sub1.c's */

#endif
