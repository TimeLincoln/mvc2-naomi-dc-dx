/*
 * ratio.c  Ratio teams (ratio.h)
 */
#include "ratio.h"

/* each list's costs by pl_type (ten to a row); RATIO_NONE: Abyss's three */
static const signed char COST[RATIO_LIST_COUNT][RATIO_CHARS] = {
    {   /* Wong 2021 */
          1,   1,   3,   1,   3,   4,   4,   2,   4,   3,
          3,   2,   3,   3,   1,   5,   4,   3,   1,   4,
          2,   0,   1,   5, 127, 127, 127,   0,   3,  -1,
          2,   3,   2,   3,   2,   0,   4,   4,   2,   2,
          3,   2,   5,   2,   5,   1,   4,   3,   3,   4,
          3,   5,   5,   4,   1,   3,   4,   0,  -1,
    },
    {   /* Wong Collection */
          1,   2,   3,   2,   2,   4,   4,   1,   4,   2,
          3,   2,   3,   3,   1,   4,   4,   2,   1,   3,
          2,   1,   1,   5, 127, 127, 127,   0,   3,   0,
          1,   2,   1,   2,   3,   0,   4,   3,   2,   3,
          2,   3,   5,   2,   5,   1,   4,   3,   3,   4,
          3,   5,   5,   4,   2,   2,   4,   1,   0,
    },
    {   /* Rebalance */
          2,   2,   3,   2,   2,   4,   4,   1,   4,   3,
          3,   1,   2,   2,   2,   4,   4,   3,   1,   3,
          2,   1,   2,   5, 127, 127, 127,   1,   3,   0,
          2,   2,   2,   2,   2,   1,   4,   4,   2,   2,
          2,   3,   5,   2,   5,   1,   4,   3,   3,   5,
          3,   5,   5,   4,   2,   2,   4,   1,   1,
    },
    {   /* Shaowebb 2018 */
          2,   2,   3,   2,   3,   4,   5,   3,   4,   3,
          3,   2,   3,   2,   3,   5,   4,   2,   1,   3,
          2,   1,   3,   5, 127, 127, 127,   1,   3,  -1,
          2,   2,   2,   2,   2,   1,   3,   4,   2,   2,
          3,   3,   5,   1,   5,   1,   4,   3,   3,   4,
          3,   4,   5,   4,   1,   2,   4,   3,   1,
    },
};

static const char* const NAMES[RATIO_LIST_COUNT] = { "Wong 2021", "Wong Collection", "Rebalance", "Shaowebb 2018" };

static RatioRules modes[RATIO_MODE_COUNT];
static char set[RATIO_MODE_COUNT];

const char* ratio_list_name(int list) {
    return list >= 0 && list < RATIO_LIST_COUNT ? NAMES[list] : "";
}

int ratio_cost(int list, int chr) {
    return list >= 0 && list < RATIO_LIST_COUNT && chr >= 0 && chr < RATIO_CHARS ? COST[list][chr] : RATIO_NONE;
}

RatioRules ratio_rules(int mode) {
    static const RatioRules off = { 0, RATIO_LIST_WONG, RATIO_BUDGET, 0 };
    return mode >= 0 && mode < RATIO_MODE_COUNT && set[mode] ? modes[mode] : off;
}

void ratio_rules_set(int mode, RatioRules r) {
    if (mode >= 0 && mode < RATIO_MODE_COUNT && r.list >= 0 && r.list < RATIO_LIST_COUNT) {
        modes[mode] = r;
        set[mode] = 1;
    }
}

int ratio_left(const RatioRules* r, const int* picked, int n) {
    int i, left = r->budget;
    for (i = 0; i < n; i++) {
        left -= ratio_cost(r->list, picked[i]);
    }
    return left;
}

static int among(const int* picked, int n, int chr) {
    int i;
    for (i = 0; i < n; i++) {
        if (picked[i] == chr) {
            return 1;
        }
    }
    return 0;
}

/* the least that slots more characters can cost, none of them among picked[0..n) */
static int cheapest(const RatioRules* r, const int* picked, int n, int slots) {
    int taken[RATIO_TEAM], i, chr, sum = 0;
    for (i = 0; i < n; i++) {
        taken[i] = picked[i];
    }
    for (; slots > 0; slots--) {
        int best = -1;
        for (chr = 0; chr < RATIO_CHARS; chr++) {
            if (ratio_cost(r->list, chr) != RATIO_NONE && (r->repeats || !among(taken, n, chr)) &&
                (best < 0 || ratio_cost(r->list, chr) < ratio_cost(r->list, best))) {
                best = chr;
            }
        }
        taken[n++] = best;
        sum += ratio_cost(r->list, best);
    }
    return sum;
}

int ratio_may_pick(const RatioRules* r, const int* picked, int n, int chr) {
    int with[RATIO_TEAM], i;
    if (n < 0 || n >= RATIO_TEAM || (!r->repeats && among(picked, n, chr))) {
        return 0;
    }
    if (!r->on) {
        return 1;
    }
    if (ratio_cost(r->list, chr) == RATIO_NONE) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        with[i] = picked[i];
    }
    with[n] = chr;
    return cheapest(r, with, n + 1, RATIO_TEAM - n - 1) <= ratio_left(r, with, n + 1);
}

int ratio_team_ok(const RatioRules* r, const int team[RATIO_TEAM]) {
    int i;
    for (i = 0; i < RATIO_TEAM; i++) {
        if ((!r->repeats && among(team, i, team[i])) || (r->on && ratio_cost(r->list, team[i]) == RATIO_NONE)) {
            return 0;
        }
    }
    return !r->on || ratio_left(r, team, RATIO_TEAM) >= 0;
}

int ratio_fill(const RatioRules* r, int team[RATIO_TEAM], int n, unsigned (*next)(void* state), void* state) {
    for (; n < RATIO_TEAM; n++) {
        int may[RATIO_CHARS], count = 0, chr;
        for (chr = 0; chr < RATIO_CHARS; chr++) {
            /* Abyss is never drawn, the rules on or off */
            if (ratio_cost(r->list, chr) != RATIO_NONE && ratio_may_pick(r, team, n, chr)) {
                may[count++] = chr;
            }
        }
        if (count == 0) {
            return 0;
        }
        team[n] = may[next(state) % (unsigned)count];
    }
    return 1;
}
