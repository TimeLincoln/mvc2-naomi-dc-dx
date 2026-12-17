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

/* VERSUS's sets. The wins needed (0: single matches), as the mode menu last chose (mvc2.cfg's vs_match) */
int host_set_to(void);
void host_set_start(int to);        /* a set begins, the score at nothing */
int host_set_win(int side);         /* a match won: 1 when it ends the set */
int host_set_would_end(int side);  /* 1 when side's next win ends the set */
int host_set_running(void);         /* a set is under way */
int host_ex(void);                  /* VERSUS's EX cards, as the mode menu last chose (mvc2.cfg's vs_ex) */
int host_arcade_ex(void);          /* ARCADE chosen as ARCADE EX */
void host_arcade_ex_set(int on);
void host_ex_set(int on);
void host_set_score_disp(void);     /* the running set's length and score, at the bottom of a screen */
void host_set_result_disp(void);    /* the last set's winner, until a mode is chosen */

/* the mode menu's choice for home_mode, kept in mvc2.cfg; the list and budget stay when it's off */
void host_ratio_set(int home_mode, const RatioRules* r);

/* a character's cost as a label centred on x, its top at y, height pixels high; red when it can't be picked */
void host_ratio_cost(const RatioRules* r, int chr, float x, float y, float height, int may);
/* a side's points left */
void host_ratio_points(int side, int left);

#endif
