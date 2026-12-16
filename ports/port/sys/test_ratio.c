/* cc -std=c99 -Wall -Wextra -I../include -I../../../include test_ratio.c ratio.c -o /tmp/tr && /tmp/tr */
#include <assert.h>
#include <stdio.h>

#include "fighter.h"
#include "ratio.h"

static unsigned step(void* s) {
    unsigned* x = s;
    *x = *x * 1664525u + 1013904223u;
    return *x >> 16;
}

int main(void) {
    RatioRules r = { 1, RATIO_LIST_WONG, RATIO_BUDGET, 0 };
    int team[RATIO_TEAM], again[RATIO_TEAM], list, i, n;
    unsigned seed = 1, seed2;

    assert(ratio_cost(RATIO_LIST_WONG, PL_CABLE) == 5 && ratio_cost(RATIO_LIST_WONG, PL_SERVBOT) == -1);
    assert(ratio_cost(RATIO_LIST_SHAOWEBB, PL_CYCLOPS) == 5 && ratio_cost(RATIO_LIST_REBALANCE, PL_ROLL) == 0);
    assert(ratio_cost(RATIO_LIST_WONG, PL_ABYSS1) == RATIO_NONE);

    /* the page's example: Sentinel, Juggernaut and Roll on Shaowebb's chart */
    r.list = RATIO_LIST_SHAOWEBB;
    team[0] = PL_SENTINEL, team[1] = PL_JUGGERNAUT, team[2] = PL_ROLL;
    assert(ratio_team_ok(&r, team) && ratio_left(&r, team, 3) == 0);

    /* two fives are 10 of 7: not even with the two that give a point back */
    r.list = RATIO_LIST_WONG;
    team[0] = PL_CABLE;
    assert(!ratio_may_pick(&r, team, 1, PL_STORM));
    assert(ratio_may_pick(&r, team, 1, PL_CYCLOPS) == 0);  /* 9, and at best -1 */
    assert(ratio_may_pick(&r, team, 1, PL_GUILE));         /* 8, and then one that gives a point back */
    assert(!ratio_may_pick(&r, team, 1, PL_CABLE));

    /* repeats: the game's own rule once all are open */
    r.repeats = 1;
    assert(ratio_may_pick(&r, team, 1, PL_CABLE) == 0);
    team[0] = PL_GUILE;
    assert(ratio_may_pick(&r, team, 1, PL_GUILE));
    r.repeats = 0;
    assert(!ratio_may_pick(&r, team, 1, PL_GUILE));
    team[0] = PL_CABLE;

    /* off: anyone not already there */
    r.on = 0;
    assert(ratio_may_pick(&r, team, 1, PL_STORM) && !ratio_may_pick(&r, team, 1, PL_CABLE));
    r.on = 1;

    for (list = 0; list < RATIO_LIST_COUNT; list++) {
        r.list = list;
        for (n = 0; n < 2000; n++) {
            seed2 = seed;
            assert(ratio_fill(&r, team, 0, step, &seed) && ratio_team_ok(&r, team));
            assert(ratio_fill(&r, again, 0, step, &seed2));
            for (i = 0; i < RATIO_TEAM; i++) {
                assert(team[i] == again[i] && (team[i] < PL_ABYSS1 || team[i] > PL_ABYSS3));
            }
        }
    }
    r.budget = -5;
    assert(!ratio_fill(&r, team, 0, step, &seed));

    assert(!ratio_rules(RATIO_MODE_VERSUS).on);
    r.budget = 7;
    ratio_rules_set(RATIO_MODE_VERSUS, r);
    assert(ratio_rules(RATIO_MODE_VERSUS).on && !ratio_rules(RATIO_MODE_ARCADE).on);
    puts("ratio: ok");
    return 0;
}
