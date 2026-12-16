/*
 * ratio_game.h  The ratio teams' settings and labels, for the game's character select (src/select.c).
 * mvc2.cfg: ratio_arcade, ratio_versus, ratio_score, ratio_training = off (as unset) or a list, wong, collection,
 * rebalance or shaowebb, and optionally a budget: "wong 7". Netplay plays without.
 */
#ifndef RATIO_GAME_H
#define RATIO_GAME_H

#include "ratio.h"

/* the rules of a home_mode's select */
RatioRules host_ratio_rules(int home_mode);

/* a character's cost as a label centred on x, its top at y, height pixels high; red when it can't be picked */
void host_ratio_cost(const RatioRules* r, int chr, float x, float y, float height, int may);
/* a side's points left */
void host_ratio_points(int side, int left);

#endif
