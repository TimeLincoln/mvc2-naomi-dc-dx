/*
 * ratio_game.c  The ratio teams' settings and labels (ratio_game.h)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mvc_fonts.h"
#include "naomi_host.h"
#include "ratio_game.h"
#ifdef MVC2_NETPLAY
#include "../net/net_play.h"
#endif

/* pl_type's home modes (include/system.h): arcade, versus, training, score attack */
static const struct {
    int home_mode;
    const char *key, *env;
} MODES[] = {
    { 0, "ratio_arcade", "MVC2_RATIO_ARCADE" },
    { 1, "ratio_versus", "MVC2_RATIO_VERSUS" },
    { 2, "ratio_training", "MVC2_RATIO_TRAINING" },
    { 7, "ratio_score", "MVC2_RATIO_SCORE" },
};

static const char* const LIST_KEYS[RATIO_LIST_COUNT] = { "wong", "collection", "rebalance", "shaowebb" };

#define MODE_COUNT ((int)(sizeof MODES / sizeof MODES[0]))

/* the mode menu's choices this run */
static RatioRules chosen[sizeof MODES / sizeof MODES[0]];
static int has_chosen[sizeof MODES / sizeof MODES[0]];

void host_ratio_set(int home_mode, const RatioRules* r) {
    char value[48];
    int i;
    for (i = 0; i < MODE_COUNT; i++) {
        if (MODES[i].home_mode == home_mode && r->list >= 0 && r->list < RATIO_LIST_COUNT) {
            chosen[i] = *r;
            has_chosen[i] = 1;
            snprintf(value, sizeof value, "%s%s %d", r->on ? "" : "off ", LIST_KEYS[r->list], r->budget);
            config_set(MODES[i].key, value);
        }
    }
}

RatioRules host_ratio_rules(int home_mode) {
    RatioRules r = { 0, RATIO_LIST_WONG, RATIO_BUDGET, 0 };
    char name[16];
    const char* v = NULL;
    int i, list, budget = RATIO_BUDGET, on = 1;
#ifdef MVC2_NETPLAY
    if (net_play()) {
        return r;       /* the two ends' files could differ */
    }
#endif
    for (i = 0; i < MODE_COUNT; i++) {
        if (MODES[i].home_mode == home_mode) {
            if (has_chosen[i]) {
                return chosen[i];
            }
            v = getenv(MODES[i].env);
            if (v == NULL && getenv("MVC2_FRAMES") == NULL) {
                v = config_get(MODES[i].key);
            }
        }
    }
    if (v != NULL && strncmp(v, "off ", 4) == 0) {
        v += 4;
        on = 0;
    }
    if (v != NULL && sscanf(v, "%15s %d", name, &budget) >= 1) {
        for (list = 0; list < RATIO_LIST_COUNT; list++) {
            if (strcmp(name, LIST_KEYS[list]) == 0) {
                r.on = on;
                r.list = list;
                r.budget = budget;
            }
        }
    }
    return r;
}

void host_ratio_cost(const RatioRules* r, int chr, float x, float y, float height, int may) {
    char text[8];
    int cost = ratio_cost(r->list, chr);
    if (cost == RATIO_NONE) {
        return;
    }
    snprintf(text, sizeof text, "%d", cost);
    host_style_text(MVC_FONT_BOLD, x - host_style_width(MVC_FONT_BOLD, text, height) * 0.5f, y, 0.3f, text, height,
                    may ? 0xffffff40u : 0xffff4040u);
}

void host_ratio_points(int side, int left) {
    char text[24];
    float w;
    snprintf(text, sizeof text, "%d %s", left, left == 1 ? "POINT" : "POINTS");
    w = host_style_width(MVC_FONT_BOLD, text, 20.0f);
    host_style_text(MVC_FONT_BOLD, side ? 624.0f - w : 16.0f, 448.0f, 0.3f, text, 20.0f, 0xffffffffu);
}

static int set_to, set_wins[2], set_winner;     /* the winner: a side + 1, once the set is over */
static int chosen_match = -1;                   /* this run's choice */

int host_set_to(void) {
    const char* v = getenv("MVC2_VS_MATCH");
    if (v == NULL && getenv("MVC2_FRAMES") == NULL) {
        v = config_get("vs_match");
    }
    return chosen_match >= 0 ? chosen_match : v != NULL ? atoi(v) : 0;
}

void host_set_start(int to) {
    char value[16];
    set_to = to;
    set_wins[0] = set_wins[1] = set_winner = 0;
    snprintf(value, sizeof value, "%d", to);
    config_set("vs_match", to != 0 ? value : "single");
    chosen_match = to;
}

int host_set_win(int side) {
    if (set_to == 0 || set_winner != 0 || side < 0 || side > 1) {
        return 0;
    }
    if (++set_wins[side] < set_to) {
        return 0;
    }
    set_winner = side + 1;
    return 1;
}

static void centred(const char* text, float y, float height) {
    host_style_text(MVC_FONT_BOLD, 320.0f - host_style_width(MVC_FONT_BOLD, text, height) * 0.5f, y, 0.2f, text,
                    height, 0xffffffffu);
}

void host_set_score_disp(void) {
    char text[40];
    if (set_to == 0 || set_winner != 0) {
        return;
    }
    snprintf(text, sizeof text, "FIRST TO %d   %d - %d", set_to, set_wins[0], set_wins[1]);
    centred(text, 452.0f, 16.0f);
}

void host_set_result_disp(void) {
    char text[48];
    if (set_winner == 0) {
        return;
    }
    snprintf(text, sizeof text, "PLAYER %d WINS THE SET  %d - %d", set_winner, set_wins[0], set_wins[1]);
    centred(text, 446.0f, 22.0f);
}

int host_set_would_end(int side) {
    return set_to != 0 && side >= 0 && side < 2 && set_wins[side] + 1 >= set_to;
}

int host_set_running(void) {
    return set_to != 0 && set_winner == 0;
}

static int chosen_ex = -1;

int host_ex(void) {
    const char* v = NULL;
    if (getenv("MVC2_FRAMES") == NULL) {
        v = config_get("vs_ex");
    }
    return chosen_ex >= 0 ? chosen_ex : v != NULL && strcmp(v, "on") == 0;
}

void host_ex_set(int on) {
    chosen_ex = on;
    config_set("vs_ex", on ? "on" : "off");
}

static int chosen_arcade_ex = -1;

int host_arcade_ex(void) {
    const char* v = NULL;
    if (getenv("MVC2_FRAMES") == NULL) {
        v = config_get("arcade_ex");
    }
    return chosen_arcade_ex >= 0 ? chosen_arcade_ex : v != NULL && strcmp(v, "on") == 0;
}

void host_arcade_ex_set(int on) {
    chosen_arcade_ex = on;
    config_set("arcade_ex", on ? "on" : "off");
}
