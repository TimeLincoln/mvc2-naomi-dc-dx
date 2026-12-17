/*
 * vs_cards.h  EX VERSUS's cards (port/sys/vs_cards.c): a snake draft of three each before the first match, a set's
 * loser taking one more after each match lost, and the multipliers the fight asks for. Plain C with no game types, so
 * port/sys/test_vs_cards.c checks it alone. Picks multiply.
 */
#ifndef VS_CARDS_H
#define VS_CARDS_H

enum {
    VC_DAMAGE,          /* the side's hits do more */
    VC_DEFENSE,         /* the hits it takes do less */
    VC_VITALITY,        /* more vitality (the bar is the same size: its hits taken are divided) */
    VC_COMBO,           /* each hit of a combo, from the second, does more */
    VC_CHIP,            /* its chip damage */
    VC_CHIP_DEF,        /* the chip damage it takes, less */
    VC_METER,           /* the gauge its attacks and hits give */
    VC_START,           /* a gauge level at the start of each match */
    VC_FAMILIES
};
#define VC_VALUES 9     /* 1, 3, 5, 7, 10, 13, 15, 17, 20 percent */
#define VC_POOL 8       /* the draft's table */
#define VC_OFFER 3      /* the loser's choice */

typedef struct {
    signed char family, value;  /* value: an index; unused by VC_START */
    signed char taken;          /* the side + 1 that has it, 0 on the table */
} VcCard;

void vc_reset(void);            /* no draft, no cards: the fight as it was */
void vc_draft(unsigned seed);   /* the table dealt for the snake draft: sides 0 1 1 0 0 1 */
void vc_perk(int side);         /* the offer dealt for a set's loser */
int vc_turn(void);              /* the side to pick, -1 when nothing is being picked */
int vc_count(void);             /* cards on the table */
const VcCard* vc_card(int i);
int vc_take(int i);             /* the side to pick takes it: 0 when taken already or no pick is due */
void vc_skip(void);             /* the pick due is passed over */
int vc_held(int side, int family);      /* cards of a family the side has */
void vc_face(int i, const char** title, char* value, int size);    /* e.g. "DAMAGE", "+10%" */
/* the bonus of a card's family the side to pick has, and with the card: 0 when there is none to show (no pick due,
   a card taken, START GAUGE) */
int vc_change(int i, char* now, char* then, int size);

/* the fight's questions, each returning its input with no cards */
int vc_hit(int damage, int attacker, int defender, int combo_hits);    /* never below 1 for a hit */
int vc_chip(int damage, int attacker, int defender);
int vc_gain(int gain, int side);
int vc_start_levels(int side);

#endif
