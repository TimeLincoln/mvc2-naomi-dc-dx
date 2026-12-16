/*
 * ratio.h  Ratio teams: each player has a budget of points for a team of three, and stronger characters cost more.
 * The lists are the SuperCombo Wiki's "Marvel vs Capcom 2/Ratios". Nothing here touches the game: character select
 * asks what may be picked. Characters are pl_type numbers (include/fighter.h).
 */
#ifndef RATIO_H
#define RATIO_H

enum {
    RATIO_LIST_WONG,            /* Justin Wong's, 2021: the page's standard */
    RATIO_LIST_WONG_COLLECTION, /* his update for the Fighting Collection */
    RATIO_LIST_REBALANCE,       /* a rebalance of his 2021 system */
    RATIO_LIST_SHAOWEBB,        /* Shaowebb's chart, 2018 */
    RATIO_LIST_COUNT
};

/* where a rule set applies; each has its own */
enum {
    RATIO_MODE_VERSUS,
    RATIO_MODE_ARCADE,
    RATIO_MODE_TRAINING,
    RATIO_MODE_SCORE_ATTACK,
    RATIO_MODE_NETWORK,         /* both ends must hold the same rules */
    RATIO_MODE_COUNT
};

#define RATIO_TEAM 3
#define RATIO_BUDGET 7          /* what the lists are made for */
#define RATIO_CHARS 59          /* pl_type's range */
#define RATIO_NONE 127          /* the cost of what no list has (Abyss) */

typedef struct {
    int on;
    int list;
    int budget;
    int repeats;    /* the team may hold a character twice (the game allows it once all are open) */
} RatioRules;

const char* ratio_list_name(int list);
int ratio_cost(int list, int chr);

/* a mode's rules (off, the first list and RATIO_BUDGET until set) */
RatioRules ratio_rules(int mode);
void ratio_rules_set(int mode, RatioRules r);

/* the points left after picked[0..n); may exceed the budget (a character can give a point) */
int ratio_left(const RatioRules* r, const int* picked, int n);

/* may chr join picked[0..n): not already there (unless repeats), and the team can still be filled within the budget. With the rules
   off, any character not already there may. */
int ratio_may_pick(const RatioRules* r, const int* picked, int n, int chr);

/* a whole team that keeps the rules */
int ratio_team_ok(const RatioRules* r, const int team[RATIO_TEAM]);

/* fills team[n..RATIO_TEAM) at random for the CPU or a random pick, from next(state) alone, so that two machines
   given the same numbers pick the same team. 0 if the budget allows none. */
int ratio_fill(const RatioRules* r, int team[RATIO_TEAM], int n, unsigned (*next)(void* state), void* state);

#endif
