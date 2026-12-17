/*
 * overlay.c  F1's cheats and overlays (hit boxes, frame data, input history), over MvC2's own fight
 *
 * Built with the game's sources: it reads the fighters' works as the game holds them. The overlays only draw; the
 * cheats write the point's and partners' vital, the sides' gauges and the clock, and are off in netplay.
 */
#include "player.h"
#include "work.h"
#include "vs_sys.h"
#include "key.h"
#include "naomi_host.h"
#include "mvc_fonts.h"
#include "vs_cards.h"
#include <stdio.h>

#define PLAYERS 6

/* ---- drawing ---- */

/* a filled quad from (x0, y0) to (x1, y1), in colour col */
static void fill(Float x0, Float y0, Float x1, Float y1, Uint32 col) {
    NLVERTEX00 v[4];
    int i;
    v[0].x = x0, v[0].y = y0;
    v[1].x = x0, v[1].y = y1;
    v[2].x = x1, v[2].y = y0;
    v[3].x = x1, v[3].y = y1;
    for (i = 0; i < 4; i++) {
        v[i].z = 0.1f;
        v[i].col = col;
    }
    nlDispStripTrnsl(4, v);
}

/* s in the menu's font, its top left at (x, y), each dot size pixels: a quad a run of lit dots */
static void words(int x, int y, const char* s, Uint32 col, int size) {
    static uint32_t dots[8][192];
    int w, i, j, k;
    for (w = 0; s[w / 6] != 0; w += 6) {
    }
    if (host_text_fn == 0 || w <= 0) {
        return;
    }
    w = w > 192 ? 192 : w;
    for (i = 0; i < 8 * 192; i++) {
        dots[0][i] = 0;
    }
    host_text_fn(&dots[0][0], 192, 8, 0, 0, s, 0xFFFFFFFFu, 1);
    for (j = 0; j < 8; j++) {
        for (i = 0; i < w; i = k + 1) {
            for (k = i; k < w && dots[j][k] != 0; k++) {
            }
            if (k > i) {
                fill((Float)(x + i * size), (Float)(y + j * size), (Float)(x + k * size), (Float)(y + (j + 1) * size), col);
            }
        }
    }
}

/* ---- the hit boxes ---- */

/* box b of w's (as hit.c's box_ck places it), in screen pixels */
static void box_draw(PLAYER_WORK* w, const HIT_BOX* b, int facing, int push, Uint32 body, Uint32 line) {
    Float x, y, hw, hh, ax, ay, bx, by, x0, x1, y0, y1, z;
    x = b->x * w->scale.x * 1.6666666f;
    x = (facing ? -x : x) + w->pos.x;
    y = b->y * w->scale.y * 2.142857f;
    y = push ? w->pos.y + y : w->pos.y - y;     /* push_ck measures its box up, box_ck the others down */
    hw = b->w * w->scale.x * 1.6666666f;
    hh = b->h * w->scale.y * 2.142857f;
    if (hw <= 0.0f || hh <= 0.0f) {
        return;
    }
    z = vs_sys_work.team_w[0][0]->pos.z;        /* the fight's plane: an effect's own depth is only its drawing's */
    nlScreenPoint(x - hw, y - hh, z, &ax, &ay, &hw);
    nlScreenPoint(x + hw, y + hh, z, &bx, &by, &hh);
    x0 = ax < bx ? ax : bx, x1 = ax < bx ? bx : ax;
    y0 = ay < by ? ay : by, y1 = ay < by ? by : ay;
    fill(x0, y0, x1, y1, body);
    fill(x0, y0, x1, y0 + 2.0f, line);
    fill(x0, y1 - 2.0f, x1, y1, line);
    fill(x0, y0, x0 + 2.0f, y1, line);
    fill(x1 - 2.0f, y0, x1, y1, line);
}

static void work_boxes(PLAYER_WORK* w, int player) {
    FRAME_BOX* f = w->frame_box;
    Uint16 hurt[4];
    int i, no;
    /* a shot's hit work isn't marked in use (be_flag 0): being in the hit check is what counts */
    if ((player && !w->be_flag) || f == NULL || w->hit_box_tbl == NULL) {
        return;
    }
    if (player) {
        box_draw(w, w->hit_box_tbl + w->pl_stance + PUSH_BOX, w->pl_dir, 1, 0x20E0E000, 0xC0E0E000);
    }
    if (w->dm_flag) {
        hurt[0] = (Uint16)f->body_box0, hurt[1] = (Uint16)f->body_box1, hurt[2] = (Uint16)f->body_box2, hurt[3] = f->body_box3;
        for (i = 0; i < 4; i++) {
            if ((no = hurt[i] & BOX_MASK) != 0) {
                box_draw(w, w->hit_box_tbl + no, w->disp_dir, 0, 0x3030E060, 0xC030E060);
            }
        }
    }
    if (w->atck_flag) {
        if ((no = f->atck_box & BOX_MASK) != 0) {
            box_draw(w, w->hit_box_tbl + no, w->disp_dir, 0, 0x50FF3030, 0xFFFF3030);
        }
        if (f->atck_box2 > 0) {
            box_draw(w, w->hit_box_tbl + (f->atck_box2 & BOX_MASK), w->disp_dir, 0, 0x50FF3030, 0xFFFF3030);
        }
    }
}

static void boxes_draw(void) {
    int i, side;
    scr_matrix_set();
    nlMakeModelViewProjectMatrix(640.0f, 480.0f);
    /* the boxes are placed by the fight's camera, then drawn flat */
    {
        static PLAYER_WORK* list[PLAYERS + 2 * HIT_W_MAX];
        int n = 0;
        for (i = 0; i < PLAYERS; i++) {
            list[n++] = &pl_work[i];
        }
        for (side = 0; side < 2; side++) {
            for (i = 0; i < hit_work_old[side]; i++) {
                if (hit_work_w[side][i]->chain_no != 0) {
                    list[n++] = hit_work_w[side][i];
                }
            }
        }
        for (i = 0; i < n; i++) {
            work_boxes(list[i], i < PLAYERS);
        }
    }
}

/* ---- the frame data ---- */

typedef struct {
    int startup, active, recovery, total, shot;     /* shot: it hits by a projectile, not by its own box */
} MOVE;

typedef struct {
    int busy, startup, active, recovery, gap;
    int pend, att_free, def_free, def_out, guarded, pend_t, hit_prev;
    int has_last, adv_ok, adv;
    int state;
    int had_shot;
    int shot;       /* the move's frames before its projectile, or -1 */
    MOVE last;
} FRAMES;

#define BAR 74
enum { F_IDLE, F_MOVE, F_STARTUP, F_ACTIVE, F_RECOVERY, F_STUN, F_BLOCK };
static FRAMES frames[2];
static Uint8 bar[2][BAR];
static int fclock, quiet;

/* standing, walking, crouching or turning: free to act */
static int is_free(const PLAYER_WORK* w) {
    return w->routine_0 == PL_FIGHT && w->routine_1 == PL_NORM &&
           (w->act_st == N_STAND || w->act_st == N_WALK || w->act_st == N_CROUCH || w->act_st == N_CROUCHING ||
            w->act_st == N_STAND_UP || w->act_st == N_TURN || w->act_st == N_CROUCH_TURN);
}

/* the frame carries an attack */
static int is_live(const PLAYER_WORK* w) {
    return w->frame_box != NULL && ((w->frame_box->atck_box & BOX_MASK) != 0 || w->frame_box->atck_box2 > 0);
}

static int is_attacking(const PLAYER_WORK* w) {
    return w->routine_0 == PL_FIGHT && w->routine_1 == PL_NORM &&
           (w->act_st == N_NML_ATCK || w->act_st == N_SPECIAL || w->act_st == N_SUPER || w->act_st == N_CMD_ATCK ||
            is_live(w));
}

/* a projectile of w's that can hit is in the game's hit check */
static int has_shot(const PLAYER_WORK* w) {
    int i, side = w->pl_no;
    for (i = 0; i < hit_work_old[side]; i++) {
        const PLAYER_WORK* e = hit_work_w[side][i];
        if (e->chain_no != 0 && e->work_no == w->work_no && e->atck_flag && is_live(e)) {
            return 1;
        }
    }
    return 0;
}

static void frames_tick(void) {
    int s, k;
    if (vs_sys_work.game_stop) {
        return;         /* a hyper combo's flash isn't counted */
    }
    if (vs_sys_work.team_w[0][0]->hit_stop && vs_sys_work.team_w[1][0]->hit_stop) {
        return;         /* a hit's stop holds both */
    }
    fclock++;
    for (s = 0; s < 2; s++) {
        PLAYER_WORK *w = vs_sys_work.team_w[s][0], *v = vs_sys_work.team_w[s ^ 1][0];
        FRAMES* f = &frames[s];
        if (!w->be_flag || w->hit_stop) {
            continue;
        }
        if (!f->busy && is_attacking(w)) {
            f->busy = 1;
            f->startup = f->active = f->recovery = f->gap = 0;
            f->shot = -1;
            f->had_shot = has_shot(w);      /* one already out isn't this move's */
            if (f->att_free < 0) {
                f->pend = 0;            /* a new move before the last was timed: its own count now */
            }
            if (!f->pend) {
                f->adv_ok = 0;
            }
        }
        if (f->busy) {
            if (w->routine_1 != PL_NORM) {
                f->busy = 0;            /* hit or thrown out of it, or a throw */
            } else if (!is_attacking(w)) {
                if (!f->active && f->shot >= 0) {
                    f->last.startup = f->shot;
                    f->last.active = 0;
                    f->last.recovery = f->startup - f->shot;
                    f->last.total = f->startup;
                    f->last.shot = 1;
                    f->has_last = 1;
                }
                f->busy = 0;
                if (f->active) {
                    /* the animation's own durations (as sf4remix lists them): the frames without a box before, with one,
                       and after */
                    f->last.shot = 0;
                    f->last.startup = f->startup;
                    f->last.active = f->active;
                    f->last.recovery = f->gap;
                    f->last.total = f->startup + f->active + f->recovery;
                    f->has_last = 1;
                }
                if (f->pend && f->att_free < 0) {
                    f->att_free = fclock;
                }
            } else if (is_live(w)) {
                f->active++;
                f->gap = 0;
            } else if (f->active == 0) {
                f->startup++;
            } else {
                f->recovery++;
                f->gap++;
            }
            if (f->busy && f->shot < 0 && !f->had_shot && has_shot(w)) {
                f->shot = f->startup;       /* the frames before this one */
            }
            f->had_shot = f->had_shot && has_shot(w);
            if (f->busy && f->hit_prev == 0 && w->hit_flag != 0) {
                f->pend = 1;
                f->pend_t = fclock;
                f->att_free = f->def_free = -1;
                f->def_out = f->adv_ok = 0;
                f->guarded = (w->hit_flag & HR_GUARD) != 0;
            }
        }
        f->hit_prev = w->hit_flag;
        f->state = w->routine_1 == PL_DAMAGE || w->routine_1 == PL_CAUGHT               ? F_STUN
                   : w->act_st == N_GUARD || w->act_st == N_AIR_GUARD                   ? F_BLOCK
                   : f->busy ? (is_live(w) ? F_ACTIVE : f->active == 0 ? F_STARTUP : F_RECOVERY)
                   : is_free(w)                                                         ? F_IDLE
                                                                                        : F_MOVE;
        if (f->pend) {
            if (!is_free(v)) {
                f->def_out = 1;
            } else if (f->def_out && f->def_free < 0) {
                f->def_free = fclock;
            }
            if (f->att_free >= 0 && f->def_free >= 0) {
                f->adv = f->def_free - f->att_free;
                f->adv_ok = 1;
                f->pend = 0;
            } else if (fclock - f->pend_t > 240) {
                f->pend = 0;
            }
        }
    }
    quiet = frames[0].state != F_IDLE || frames[1].state != F_IDLE ? 0 : quiet + 1;
    if (quiet < BAR) {
        for (s = 0; s < 2; s++) {
            for (k = 0; k < BAR - 1; k++) {
                bar[s][k] = bar[s][k + 1];
            }
            bar[s][BAR - 1] = (Uint8)frames[s].state;
        }
    }
}

static void frames_draw(void) {
    static const Uint32 col[7] = { 0x40404040, 0xA0707080, 0xFF30C030, 0xFFE03030, 0xFF3070E0, 0xFFE0C030, 0xFFFF9020 };
    int s, k;
    fill(58.0f, 389.0f, 582.0f, 414.0f, 0xA0000000);
    for (s = 0; s < 2; s++) {
        Float y = 391.0f + s * 11.0f;
        for (k = 0; k < BAR; k++) {
            Float x = 62.0f + k * 7.0f;
            fill(x, y, x + 6.0f, y + 9.0f, col[bar[s][k]]);
        }
    }
    for (s = 0; s < 2; s++) {
        FRAMES* f = &frames[s];
        char line[6][32];
        int n = 0, x = s ? 456 : 12;
        sprintf(line[n++], "P%d", s + 1);
        if (f->has_last) {
            sprintf(line[n++], "STARTUP  %d", f->last.startup);
            if (f->last.shot) {
                sprintf(line[n++], "ACTIVE   PROJ");
            } else {
                sprintf(line[n++], "ACTIVE   %d", f->last.active);
            }
            sprintf(line[n++], "RECOVERY %d", f->last.recovery);
            sprintf(line[n++], "TOTAL    %d", f->last.total);
            if (f->adv_ok) {
                sprintf(line[n++], "%s  %+d", f->guarded ? "ADV BLK" : "ADV HIT", f->adv);
            } else {
                sprintf(line[n++], "ADV      --");
            }
        }
        fill(x - 4.0f, 284.0f, x + 176.0f, 288.0f + n * 16.0f, 0xA0000000);
        for (k = 0; k < n; k++) {
            words(x, 288 + k * 16, line[k], 0xFFFFFFFF, 2);
        }
    }
}

/* ---- the input history: a row each time a side's input changes to something held, the newest at the top ---- */

#define ROWS_ 10
static Uint16 history[2][ROWS_], was[2];

static void inputs_tick(void) {
    int s, i;
    for (s = 0; s < 2; s++) {
        PLAYER_WORK* w = vs_sys_work.team_w[s][0];
        Uint16 now = w->be_flag ? (Uint16)(w->pad_sw.now & (KEY_LEVER | KEY_BUTTON)) : 0;
        if (now != was[s] && now) {
            for (i = ROWS_ - 1; i > 0; i--) {
                history[s][i] = history[s][i - 1];
            }
            history[s][0] = now;
        }
        was[s] = now;
    }
}

/* a triangle-headed arrow at (cx, cy) toward (dx, dy), each -1, 0 or 1 */
static void arrow(Float cx, Float cy, int dx, int dy) {
    Float k = dx && dy ? 0.70711f : 1.0f, ux = dx * k, uy = dy * k;
    int i;
    for (i = 0; i < 9; i++) {           /* the head, in slices from its tip */
        Float px = cx + ux * (8 - i), py = cy + uy * (8 - i), h = i * 0.5f + 0.5f;
        fill(px - (uy < 0 ? -uy : uy) * h - 1.0f, py - (ux < 0 ? -ux : ux) * h - 1.0f, px + (uy < 0 ? -uy : uy) * h + 1.0f,
             py + (ux < 0 ? -ux : ux) * h + 1.0f, 0xFFFFFFFF);
    }
    for (i = 0; i < 7; i++) {           /* the shaft */
        fill(cx - ux * i - 2.0f, cy - uy * i - 2.0f, cx - ux * i + 2.0f, cy - uy * i + 2.0f, 0xFFFFFFFF);
    }
}

/* glyph id at (x, y): a quad a run of like dots, the colours rounded so the runs are longer */
static void icon(int id, int x, int y) {
    const uint32_t* p = host_icons[id];
    int i, j, k;
    for (j = 0; j < HOST_ICON; j++, p += HOST_ICON) {
        for (i = 0; i < HOST_ICON; i = k) {
            Uint32 c = p[i] & 0xE0E0E0E0u;
            for (k = i + 1; k < HOST_ICON && (p[k] & 0xE0E0E0E0u) == c; k++) {
            }
            if (c >> 24) {
                c |= c >> 3 & 0x1C1C1C1Cu;
                c |= c >> 6 & 0x03030303u;
                fill((Float)(x + i), (Float)(y + j), (Float)(x + k), (Float)(y + j + 1), c);
            }
        }
    }
}

static void inputs_draw(void) {
    static const struct {
        Uint16 key;
        int glyph;              /* -1: the assists have none, their name instead */
        const char* name;
        Uint32 col;
    } button[6] = {
        { KEY_LP, 8, "LP", 0xFF30B0FF }, { KEY_HP, 10, "HP", 0xFFFF3030 }, { KEY_A1, -1, "A1", 0xFF30C030 },
        { KEY_LK, 11, "LK", 0xFF30B0FF }, { KEY_HK, 13, "HK", 0xFFFF3030 }, { KEY_A2, -1, "A2", 0xFF30C030 },
    };
    /* the glyph of each stick way, by (dy + 1) * 3 + dx + 1 */
    static const int way[9] = { 7, 0, 1, 6, -1, 2, 5, 4, 3 };
    int s, i, b;
    for (s = 0; s < 2; s++) {
        for (i = 0; i < ROWS_; i++) {
            Uint16 k = history[s][i];
            int y = 90 + i * (HOST_ICON + 1), left = s ? 640 - 144 : 10, x = left + HOST_ICON + 4;
            int dx = (k & KEY_RIGHT) ? 1 : (k & KEY_LEFT) ? -1 : 0, dy = (k & KEY_DOWN) ? 1 : (k & KEY_UP) ? -1 : 0;
            if (dx || dy) {
                int id = way[(dy + 1) * 3 + dx + 1];
                if (host_icons[id]) {
                    icon(id, left, y);
                } else {
                    arrow((Float)(left + HOST_ICON / 2), (Float)(y + HOST_ICON / 2), dx, dy);
                }
            }
            for (b = 0; b < 6; b++) {
                if (k & button[b].key) {
                    if (button[b].glyph >= 0 && host_icons[button[b].glyph]) {
                        icon(button[b].glyph, x, y);
                    } else {
                        fill((Float)x, (Float)(y + 2), (Float)(x + 18), (Float)(y + 16), 0xC0000000);
                        words(x + 3, y + 5, button[b].name, button[b].col, 1);
                    }
                    x += HOST_ICON + 2;
                }
            }
        }
    }
}

/* ---- the game's hooks ---- */

/* each frame of a fight, before the hits: so none takes a fighter from full to beaten */
void host_cheat_apply(void) {
    int i, s;
    if (vs_sys_work.vs_st != VS_FIGHT) {
        return;
    }
    for (i = 0; i < PLAYERS; i++) {
        PLAYER_WORK* w = &pl_work[i];
        if ((host_cheats & (w->pl_no ? HOST_CHEAT_VITAL_P2 : HOST_CHEAT_VITAL_P1)) && w->be_flag && w->vital_new > 0) {
            w->vital_new = w->vital_red = 144;
        }
    }
    for (s = 0; s < 2; s++) {
        if (host_cheats & (s ? HOST_CHEAT_GAUGE_P2 : HOST_CHEAT_GAUGE_P1)) {
            vs_sys_work.gauge_level[s] = 5;
            vs_sys_work.gauge[s] = 0;
        }
    }
    if ((host_cheats & HOST_CHEAT_TIME) && vs_sys_work.round_time > 0) {
        vs_sys_work.round_time = 99;
    }
}

/* once a game frame of a fight, after the works have moved */
void host_overlay_tick(void) {
    if (vs_sys_work.vs_st != VS_FIGHT) {
        return;
    }
    if (host_framedata) {
        frames_tick();
    }
    if (host_inputs) {
        inputs_tick();
    }
}

/* over the fight's picture */
void host_overlay_draw(void) {
    if (vs_sys_work.vs_st < VS_FIGHT || !(host_hitboxes | host_framedata | host_inputs)) {
        return;
    }
    if (host_hitboxes) {
        boxes_draw();
    }
    scr_2d_matrix_set();
    nlDispStripCoordMode(0);
    nlSetCommonTextureOffset(0);
    if (host_inputs) {
        inputs_draw();
    }
    if (host_framedata) {
        frames_draw();
    }
}

/* ---- the EX cards ---- */

static Float card_lift; /* how far the card being drawn stands in front of the others */

static void card_box(Float x0, Float y0, Float x1, Float y1, Float z, Uint32 col) {
    NLVERTEX00 v[4];
    int i;
    v[0].x = x0, v[0].y = y0;
    v[1].x = x0, v[1].y = y1;
    v[2].x = x1, v[2].y = y0;
    v[3].x = x1, v[3].y = y1;
    for (i = 0; i < 4; i++) {
        v[i].z = z - card_lift;
        v[i].col = col;
    }
    nlDispStripTrnsl(4, v);
}

/* s centred on cx, its top at y, made smaller where it would be wider than most */
static void card_text(int style, Float cx, Float y, const char* s, Float height, Float most, Uint32 argb) {
    Float w = host_style_width(style, s, height);
    if (w > most) {
        y += (height - height * most / w) / 2.0f;
        height = height * most / w;
        w = most;
    }
    host_style_text(style, cx - w / 2.0f, y, 3.0f - card_lift, s, height, argb);
}

static void card_line(Float cx, Float y, const char* s, Float height, Float most, Uint32 argb) {
    card_text(MVC_FONT_MENU, cx, y, s, height, most, argb);
}

/* one card: a framed box in its family's colour, its title on a band, the value large, what it does, and who has it.
   (x0, y0) is its corner at full size k = 1; tall is its height there, and change shows what the stat becomes */
static void card_draw(int n, Float x0, Float y0, Float k, Float tall, int sel, int change) {
    static const Uint32 family[VC_FAMILIES] = {
        0xe03030, 0x3070e0, 0x30b040, 0xe060a0, 0xa040d0, 0x20c0c0, 0xe0c020, 0xe08020,
        0x40d0a0, 0x8090ff, 0xff7090, 0x80d040,
    };
    const VcCard* c = vc_card(n);
    Float x1 = x0 + 142.0f * k, y1 = y0 + tall * k, cx = x0 + 71.0f * k, most = 134.0f * k;
    const char* title;
    char value[16], now[16], then[16], line[24], l1[24], l2[24];
    Uint32 edge = 0xff000000u | family[(int)c->family];
    /* a demerit's lettering is all yellow */
    Uint32 white = c->neg ? 0xffffff00 : 0xffffffff, soft = c->neg ? 0xffffff00 : 0xffe0e0e0;

    vc_face(n, &title, value, sizeof value);
    if (sel) {
        card_box(x0 - 6.0f, y0 - 6.0f, x1 + 6.0f, y1 + 6.0f, 3.4f, 0xffffffff);
    }
    card_box(x0 - 3.0f, y0 - 3.0f, x1 + 3.0f, y1 + 3.0f, 3.3f, edge);
    card_box(x0, y0, x1, y1, 3.2f, c->taken ? 0xff303030 : 0xf8181008);
    card_box(x0, y0, x1, y0 + 28.0f * k, 3.1f, edge);
    vc_lines(n, l1, l2, sizeof l1);
    card_text(MVC_FONT_BOLD, cx, y0 + 6.0f * k, title, 17.0f * k, most, white);
    card_line(cx, y0 + 38.0f * k, value, 30.0f * k, most, white);
    card_line(cx, y0 + 78.0f * k, l1, 14.0f * k, most, soft);
    card_line(cx, y0 + 98.0f * k, l2, 14.0f * k, most, soft);
    if (change && vc_change(n, now, then, sizeof now)) {
        card_box(x0 + 12.0f * k, y0 + 124.0f * k, x1 - 12.0f * k, y0 + 124.0f * k + 2.0f, 3.1f, edge);
        sprintf(line, "NOW %s", now);
        card_line(cx, y0 + 136.0f * k, line, 18.0f * k, most, white);
        sprintf(line, "NEW %s", then);
        card_line(cx, y0 + 164.0f * k, line, 18.0f * k, most, 0xffffff00);
    }
    if (c->taken) {
        card_text(MVC_FONT_BOLD, cx, y0 + (tall - 36.0f) * k, c->taken == 1 ? "PLAYER 1" : "PLAYER 2", 20.0f * k, most,
                  c->taken == 1 ? 0xffff5040 : 0xff50b0ff);
    } else if (vc_turn() >= 0 && !vc_ok(n)) {
        card_line(cx, y0 + (tall - 32.0f) * k, "NO EFFECT NOW", 14.0f * k, most, 0xffff4040);
    }
}

#define ZOOM_FRAMES 5 /* the draft's card under the cursor comes forward this fast */

/* the draft's card under the cursor: raised, a quarter larger, with what it changes; kept on the screen */
static void card_zoom(int n, Float x0, Float y0) {
    static int last = -1, frame;
    char now[16], then[16];
    Float t, k, tall, x, y;

    if (n != last) {
        last = n;
        frame = 0;
    }
    if (frame < ZOOM_FRAMES) {
        frame++;
    }
    t = (Float)frame / ZOOM_FRAMES;
    k = 1.0f + 0.25f * t;
    tall = 170.0f + (vc_change(n, now, then, sizeof now) ? 26.0f * t : 0.0f);
    x = x0 + 71.0f - 71.0f * k;
    y = y0 + 85.0f - tall * k / 2.0f - 4.0f * t;
    x = x < 10.0f ? 10.0f : x > 630.0f - 142.0f * k ? 630.0f - 142.0f * k : x;
    y = y < 60.0f ? 60.0f : y > 470.0f - tall * k ? 470.0f - tall * k : y;
    card_lift = 0.7f;
    card_draw(n, x, y, k, tall, 1, frame >= 3);
    card_lift = 0.0f;
}

static int cards_clock; /* seconds left to choose, shown at the top right; 0 for none */

void host_cards_clock(int seconds) {
    cards_clock = seconds;
}

/* the whole table over a darkened screen: four to a row for the draft's eight, one row for three */
void host_cards_disp(const char* head, unsigned head_col, int cursor, const char* foot, const char* keys) {
    int i, n = vc_count();
    card_box(0.0f, 0.0f, 640.0f, 480.0f, 3.5f, 0xb0000000);
    card_line(320.0f, 24.0f, head, 30.0f, 560.0f, head_col);
    if (cards_clock > 0) {
        char left[8];
        sprintf(left, "%d", cards_clock);
        card_line(604.0f, 24.0f, left, 30.0f, 50.0f, cards_clock <= (n > VC_OFFER ? 1 : 3) ? 0xffff4040 : 0xffffffff);
    }
    for (i = 0; i < n; i++) {
        Float x = 22.0f + (i % 4) * 151.0f, y = 74.0f + (i / 4) * 190.0f;

        if (n <= VC_OFFER) {
            card_draw(i, 97.0f + i * 151.0f, 140.0f, 1.0f, 196.0f, i == cursor, 1);
        } else if (i != cursor || vc_turn() < 0) {
            card_draw(i, x, y, 1.0f, 170.0f, 0, 0);
        } else {
            card_zoom(i, x, y);
        }
    }
    if (foot != 0) {
        card_box(40.0f, 368.0f, 600.0f, 434.0f, 3.2f, 0xb0000000);
        card_line(320.0f, 374.0f, foot, 19.0f, 540.0f, 0xffffffff);
        card_line(320.0f, 405.0f, keys, 18.0f, 540.0f, 0xffffffff);
    }
}
