/* pl_act.h for a module built against the older pl_act_set, with the act an int. Include it in
   place of pl_act.h. */
#ifndef PL_ACT_OLD_H
#define PL_ACT_OLD_H

#include "pl_work.h"

extern int pl_act_set( PLAYER_WORK *pl_w, int act );

#include "pl_act.h"	/* the rest of pl_act.c's */

#endif
