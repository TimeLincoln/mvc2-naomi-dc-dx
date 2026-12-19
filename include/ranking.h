/* The rankings (ranking.c): their screens, the tables' defaults and a team's entry. */
#ifndef RANKING_H
#define RANKING_H

#include "pl_work.h"

extern void RankingMain( void );
extern void RankDemoMain( void );
extern void rank_data_init( void );
extern void rank_name_chk( void );
extern void rank_entry( PLAYER_WORK *wk );
extern void vs_rank_entry( PLAYER_WORK *wk );

#endif
