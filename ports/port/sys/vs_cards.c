/*
 * vs_cards.c  EX VERSUS's cards (vs_cards.h)
 */
#include <stdio.h>
#include <string.h>

#include "vs_cards.h"

static const int PCT[VC_VALUES] = { 1, 3, 5, 7, 10, 13, 15, 17, 20 };
static const char* const TITLES[VC_FAMILIES] = {
    "DAMAGE", "DEFENSE", "VITALITY", "COMBO", "CHIP", "CHIP GUARD", "METER", "START GAUGE",
    "ASSIST WAIT", "ASSISTS", "RED HEALTH", "REGEN",
};
static const int ORDER[] = { 0, 1, 1, 0, 0, 1 };
#define PICKS ((int)(sizeof ORDER / sizeof ORDER[0]))

static VcCard table[VC_POOL];
static int cards, pick, picks, perk_side = -1;
static double mult[2][VC_FAMILIES];
static int held[2][VC_FAMILIES];
static int extra[2], regen[2];          /* more assists, 0 or 1; percent of the bar regained a minute */

#define RARE_FIRST VC_ASSIST_WAIT
#define RARE_PERCENT 10                 /* of each card dealt */
#define PENALTY_PERCENT 15              /* of those that have a demerit, where there is score */
#define PAY_PER_PERCENT 40000000        /* 20% pays ten rerolls */
#define VITAL_BAR 144
static unsigned state = 1;

static int roll(int n) {
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return (int)(state % (unsigned)n);
}

void vc_reset(void) {
    int s, f;
    cards = pick = picks = 0;
    perk_side = -1;
    for (s = 0; s < 2; s++) {
        extra[s] = regen[s] = 0;
        for (f = 0; f < VC_FAMILIES; f++) {
            mult[s][f] = 1.0;
            held[s][f] = 0;
        }
    }
}

static int valueless(int family) {
    return family == VC_START || family == VC_ASSIST_COUNT;
}

/* n cards, no two alike */
static void deal(int n, int penalties) {
    int i, k;
    for (i = 0; i < n; i++) {
        for (;;) {
            VcCard* c = &table[i];
            c->family = (signed char)(roll(100) < RARE_PERCENT ? RARE_FIRST + roll(VC_FAMILIES - RARE_FIRST)
                                                               : roll(RARE_FIRST));
            c->value = valueless(c->family) ? 0 : (signed char)roll(VC_VALUES);
            c->neg = penalties && c->family != VC_START && c->family != VC_REGEN && roll(100) < PENALTY_PERCENT;
            for (k = 0; k < i && !(table[k].family == c->family && table[k].value == c->value && table[k].neg == c->neg); k++) {
            }
            if (k == i) {
                break;
            }
        }
        table[i].taken = 0;
    }
    cards = n;
    pick = 0;
}

void vc_draft(unsigned seed) {
    vc_reset();
    state = seed ? seed : 1;
    deal(VC_POOL, 0);
    picks = PICKS;
}

void vc_perk(int side, int penalties) {
    if (side != 0 && side != 1) {
        return;
    }
    deal(VC_OFFER, penalties);
    perk_side = side;
    picks = 1;
}

int vc_turn(void) {
    if (pick >= picks) {
        return -1;
    }
    return perk_side >= 0 ? perk_side : ORDER[pick];
}

int vc_count(void) {
    return cards;
}

const VcCard* vc_card(int i) {
    return i >= 0 && i < cards ? &table[i] : NULL;
}

/* the families whose good direction is down */
static int lower_is_better(int family) {
    return family == VC_DEFENSE || family == VC_CHIP_DEF || family == VC_ASSIST_WAIT;
}

/* a card's percent: the assist wait and the red health speed are small things, five times as large */
static int percent(const VcCard* c) {
    return PCT[(int)c->value] * (c->family == VC_ASSIST_WAIT || c->family == VC_RED_SPEED ? 5 : 1);
}

static int goes_up(const VcCard* c) {
    return lower_is_better(c->family) == (c->neg != 0);
}

/* a multiplier with the card: it compounds */
static double with_card(double m, const VcCard* c) {
    int pct = percent(c);
    m *= goes_up(c) ? 1.0 + pct / 100.0 : 1.0 - (pct < 100 ? pct : 100) / 100.0;
    return m < 0.0 ? 0.0 : m;
}

int vc_ok(int i) {
    int side = vc_turn();
    const VcCard* c = vc_card(i);
    if (side < 0 || c == NULL || c->taken) {
        return 0;
    }
    return c->family != VC_ASSIST_COUNT || extra[side] == (c->neg ? 1 : 0);
}

int vc_pay(int i) {
    const VcCard* c = vc_card(i);
    if (c == NULL || !c->neg) {
        return 0;
    }
    /* one assist fewer pays as a 10% card does */
    return (c->family == VC_ASSIST_COUNT ? 10 : PCT[(int)c->value]) * PAY_PER_PERCENT;
}

int vc_take(int i) {
    int side = vc_turn(), f;
    if (!vc_ok(i)) {
        return 0;
    }
    f = table[i].family;
    table[i].taken = (signed char)(side + 1);
    held[side][f]++;
    if (f == VC_ASSIST_COUNT) {
        extra[side] = table[i].neg ? 0 : 1;
    } else if (f == VC_REGEN) {
        regen[side] += PCT[(int)table[i].value];
    } else if (f != VC_START) {
        mult[side][f] = with_card(mult[side][f], &table[i]);
    }
    pick++;
    return 1;
}

void vc_skip(void) {
    pick = picks;
}

int vc_held(int side, int family) {
    return side >= 0 && side < 2 && family >= 0 && family < VC_FAMILIES ? held[side][family] : 0;
}

void vc_face(int i, const char** title, char* value, int size) {
    const VcCard* c = vc_card(i);
    *title = c != NULL ? TITLES[(int)c->family] : "";
    if (c == NULL) {
        snprintf(value, size, "%s", "");
    } else if (c->family == VC_START) {
        snprintf(value, size, "+1 LEVEL");
    } else if (c->family == VC_ASSIST_COUNT) {
        snprintf(value, size, c->neg ? "-1" : "+1");
    } else {
        snprintf(value, size, "%s%d%%", goes_up(c) ? "+" : "-", percent(c));
    }
}

void vc_lines(int i, char* l1, char* l2, int size) {
    static const char* const good[VC_FAMILIES][2] = {
        { "YOUR HITS", "DO MORE" },           { "HITS YOU TAKE", "DO LESS" },    { "YOUR TEAM HAS", "MORE VITALITY" },
        { "COMBO HITS", "DO MORE" },          { "YOUR CHIP", "DOES MORE" },      { "CHIP YOU TAKE", "DOES LESS" },
        { "YOUR GAUGE", "FILLS FASTER" },     { "A GAUGE LEVEL", "EACH MATCH" }, { "ASSISTS LEAVE", "SOONER" },
        { "CALL BOTH", "ASSISTS AT ONCE" },   { "RED HEALTH", "HEALS FASTER" },  { "HEAL PAST RED", "EACH MINUTE" },
    };
    static const char* const bad[VC_FAMILIES] = {
        "YOU HIT SOFTER", "YOU TAKE MORE", "LESS VITALITY", "COMBOS HIT SOFTER", "LESS CHIP DAMAGE", "YOU TAKE MORE CHIP",
        "GAUGE FILLS SLOWER", "", "ASSISTS STAY LONGER", "ONE ASSIST AT A TIME", "RED HEALS SLOWER", "",
    };
    const VcCard* c = vc_card(i);
    l1[0] = l2[0] = 0;
    if (c == NULL) {
        return;
    }
    if (c->neg) {
        snprintf(l1, (size_t)size, "%s", bad[(int)c->family]);
        snprintf(l2, (size_t)size, "PAYS %d", vc_pay(i));
    } else {
        snprintf(l1, (size_t)size, "%s", good[(int)c->family][0]);
        snprintf(l2, (size_t)size, "%s", good[(int)c->family][1]);
    }
}

/* a family's multiplier as the change it makes: "+10%", "-10%"; a tenth shown only when there is one */
static void bonus_text(char* out, int size, double m) {
    int tenths = (int)((m > 1.0 ? m - 1.0 : 1.0 - m) * 1000.0 + 0.5);
    const char* sign = tenths == 0 ? "" : m < 1.0 ? "-" : "+";
    if (tenths % 10 != 0) {
        snprintf(out, (size_t)size, "%s%d.%d%%", sign, tenths / 10, tenths % 10);
    } else {
        snprintf(out, (size_t)size, "%s%d%%", sign, tenths / 10);
    }
}

int vc_change(int i, char* now, char* then, int size) {
    const VcCard* c = vc_card(i);
    int side = vc_turn(), f;
    double m;
    if (side < 0 || c == NULL || c->taken || c->family == VC_START) {
        return 0;
    }
    f = c->family;
    if (f == VC_ASSIST_COUNT) {
        snprintf(now, (size_t)size, "%d", 1 + extra[side]);
        snprintf(then, (size_t)size, "%d", c->neg ? 1 : 2);
        return vc_ok(i);
    }
    if (f == VC_REGEN) {
        snprintf(now, (size_t)size, "%s%d%%", regen[side] ? "+" : "", regen[side]);
        snprintf(then, (size_t)size, "+%d%%", regen[side] + PCT[(int)c->value]);
        return 1;
    }
    m = mult[side][f];
    bonus_text(now, size, m);
    bonus_text(then, size, with_card(m, c));
    return 1;
}

static int sides(int a, int d) {
    return (a == 0 || a == 1) && (d == 0 || d == 1);
}

int vc_hit(int damage, int attacker, int defender, int combo_hits) {
    double v;
    if (damage <= 0 || !sides(attacker, defender)) {
        return damage;
    }
    v = damage * mult[attacker][VC_DAMAGE] * mult[defender][VC_DEFENSE] / mult[defender][VC_VITALITY];
    if (combo_hits >= 2) {
        v *= mult[attacker][VC_COMBO];
    }
    /* the fraction carried by chance, so that small hits feel a small card */
    damage = (int)v;
    damage += roll(1000) < (int)((v - damage) * 1000.0);
    return damage < 1 ? 1 : damage;
}

int vc_chip(int damage, int attacker, int defender) {
    double v;
    if (damage <= 0 || !sides(attacker, defender)) {
        return damage;
    }
    v = damage * mult[attacker][VC_CHIP] * mult[defender][VC_CHIP_DEF] / mult[defender][VC_VITALITY];
    damage = (int)v;
    damage += roll(1000) < (int)((v - damage) * 1000.0);
    return damage;
}

int vc_gain(int gain, int side) {
    double v;
    if (gain <= 0 || (side != 0 && side != 1)) {
        return gain;
    }
    v = gain * mult[side][VC_METER];
    gain = (int)v;
    return gain + (roll(1000) < (int)((v - gain) * 1000.0));
}

int vc_start_levels(int side) {
    return vc_held(side, VC_START);
}

int vc_assist_wait(int frames, int side) {
    return side == 0 || side == 1 ? (int)(frames * mult[side][VC_ASSIST_WAIT] + 0.5) : frames;
}

int vc_assist_extra(int side) {
    return side == 0 || side == 1 ? extra[side] : 0;
}

int vc_red_reload(int frames, int side) {
    double v;
    int n;
    if ((side != 0 && side != 1) || mult[side][VC_RED_SPEED] == 1.0) {
        return frames;
    }
    /* never slower than a quarter of the game's speed, whatever the demerits */
    v = frames / (mult[side][VC_RED_SPEED] > 0.25 ? mult[side][VC_RED_SPEED] : 0.25);
    n = (int)v;
    return n + (roll(1000) < (int)((v - n) * 1000.0));
}

int vc_regen_tick(int side) {
    /* percent of the bar a minute: 3600 frames */
    return (side == 0 || side == 1) && regen[side] > 0 && roll(3600 * 100) < regen[side] * VITAL_BAR;
}
