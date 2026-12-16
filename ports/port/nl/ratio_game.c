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

RatioRules host_ratio_rules(int home_mode) {
    RatioRules r = { 0, RATIO_LIST_WONG, RATIO_BUDGET, 0 };
    char name[16];
    const char* v = NULL;
    int i, list, budget = RATIO_BUDGET;
#ifdef MVC2_NETPLAY
    if (net_play()) {
        return r;       /* the two ends' files could differ */
    }
#endif
    for (i = 0; i < (int)(sizeof MODES / sizeof MODES[0]); i++) {
        if (MODES[i].home_mode == home_mode) {
            v = getenv(MODES[i].env);
            if (v == NULL && getenv("MVC2_FRAMES") == NULL) {
                v = config_get(MODES[i].key);
            }
        }
    }
    if (v != NULL && sscanf(v, "%15s %d", name, &budget) >= 1) {
        for (list = 0; list < RATIO_LIST_COUNT; list++) {
            if (strcmp(name, LIST_KEYS[list]) == 0) {
                r.on = 1;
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
                    may ? 0xffffffffu : 0xffff4040u);
}

void host_ratio_points(int side, int left) {
    char text[24];
    float w;
    snprintf(text, sizeof text, "%d %s", left, left == 1 ? "POINT" : "POINTS");
    w = host_style_width(MVC_FONT_BOLD, text, 18.0f);
    /* by the middle: the corners hold the assist type box and the names */
    host_style_text(MVC_FONT_BOLD, side ? 336.0f : 304.0f - w, 450.0f, 0.3f, text, 18.0f, 0xffffff60u);
}
