/*
 * vs_cards.c  EX VERSUS's cards (vs_cards.h)
 */
#include <stdio.h>
#include <string.h>

#include "vs_cards.h"

static const int PCT[VC_VALUES] = { 1, 3, 5, 7, 10, 13, 15, 17, 20 };
static const char* const TITLES[VC_FAMILIES] = {
    "DAMAGE", "DEFENSE", "VITALITY", "COMBO", "CHIP", "CHIP GUARD", "METER", "START GAUGE",
};
static const int ORDER[] = { 0, 1, 1, 0, 0, 1 };
#define PICKS ((int)(sizeof ORDER / sizeof ORDER[0]))

static VcCard table[VC_POOL];
static int cards, pick, picks, perk_side = -1;
static double mult[2][VC_FAMILIES];
static int held[2][VC_FAMILIES];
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
        for (f = 0; f < VC_FAMILIES; f++) {
            mult[s][f] = 1.0;
            held[s][f] = 0;
        }
    }
}

/* n cards, no two alike; the start gauge at most once */
static void deal(int n) {
    int i, k;
    for (i = 0; i < n; i++) {
        for (;;) {
            table[i].family = (signed char)roll(VC_FAMILIES);
            table[i].value = table[i].family == VC_START ? 0 : (signed char)roll(VC_VALUES);
            for (k = 0; k < i && !(table[k].family == table[i].family && table[k].value == table[i].value); k++) {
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
    deal(VC_POOL);
    picks = PICKS;
}

void vc_perk(int side) {
    if (side != 0 && side != 1) {
        return;
    }
    deal(VC_OFFER);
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

int vc_take(int i) {
    int side = vc_turn(), f;
    if (side < 0 || i < 0 || i >= cards || table[i].taken) {
        return 0;
    }
    f = table[i].family;
    table[i].taken = (signed char)(side + 1);
    held[side][f]++;
    if (f != VC_START) {
        /* a guard card takes its share off what the others left */
        mult[side][f] *= f == VC_DEFENSE || f == VC_CHIP_DEF ? 1.0 - PCT[(int)table[i].value] / 100.0
                                                             : 1.0 + PCT[(int)table[i].value] / 100.0;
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
    } else {
        snprintf(value, size, "%s%d%%", c->family == VC_DEFENSE || c->family == VC_CHIP_DEF ? "-" : "+",
                 PCT[(int)c->value]);
    }
}

/* a family's multiplier as the bonus it makes: "+10%", or "-10%" for a guard's; a tenth shown only when there is one */
static void bonus_text(char* out, int size, int family, double m) {
    int less = family == VC_DEFENSE || family == VC_CHIP_DEF;
    int tenths = (int)((less ? 1.0 - m : m - 1.0) * 1000.0 + 0.5);
    const char* sign = tenths == 0 ? "" : less ? "-" : "+";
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
    m = mult[side][f];
    bonus_text(now, size, f, m);
    m *= f == VC_DEFENSE || f == VC_CHIP_DEF ? 1.0 - PCT[(int)c->value] / 100.0 : 1.0 + PCT[(int)c->value] / 100.0;
    bonus_text(then, size, f, m);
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
