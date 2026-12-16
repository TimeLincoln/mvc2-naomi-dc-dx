/*
 * mvc_fonts.c  Text in the game's own lettering (mvc_fonts.h): each letter a rectangle of one of the disc's
 * textures, drawn as a sprite
 */
#include <stdlib.h>
#include <string.h>

#include "mvc_fonts.h"
#include "nl_port.h"

typedef struct {
    const char* file;
    long offset;            /* of the texture's source in the file */
    int width, height, type;
} Sheet;

typedef struct {
    char c;
    unsigned char sheet, x, y, w, h;    /* the rectangle: the letter and its outline */
    signed char dy;                     /* its top, from the line's baseline */
    unsigned char left, body;           /* the letter's body: from the rectangle's left, and its width */
} Glyph;

typedef struct {
    const Glyph* glyph;
    int count, cap, stand_in;
} Style;

#include "mvc_fonts_table.h"

#define SHEET_COUNT (int)(sizeof SHEETS / sizeof SHEETS[0])
#define FIRST_SLOT 0xf80    /* texture slots the game has no use for */

typedef struct {            /* NLsprarg (nl_sprite.c) */
    int32_t sprno;
    float x, y, z;
    float zm_x, zm_y;
    float u0, v0, u1, v1;
    int32_t ang;
    float trnsl;
    int32_t listType;
    int32_t attr;
    int32_t base_color;
    int32_t offset_color;
    int32_t reserved[4];
} Sprite;

int nlSprPut(void* arg);
/* dc_gd.c: a handle apart from the game's, then the SDK's calls on it (0: done) */
struct gd_file;
struct gd_file* dc_gd_open_host(const char* fname);
int32_t gdFsSeek(struct gd_file* gd, int32_t sector, int32_t from);
int32_t gdFsRead(struct gd_file* gd, int32_t sectors, void* buf);
void gdFsClose(struct gd_file* gd);

static void* source[SHEET_COUNT];
static char missing[SHEET_COUNT];

/* the sheet's source as the file has it */
static void* sheet_read(const Sheet* s) {
    size_t bytes = (size_t)s->width * s->height * 2;
    long first = s->offset / 2048, skip = s->offset % 2048;
    int sectors = (int)((skip + bytes + 2047) / 2048);
    unsigned char *buf, *out = NULL;
    struct gd_file* gd = dc_gd_open_host(s->file);
    if (gd == NULL) {
        return NULL;
    }
    buf = calloc((size_t)sectors, 2048);
    if (buf != NULL && gdFsSeek(gd, (int32_t)first, 0) == 0 && gdFsRead(gd, sectors, buf) >= 0 &&
        (out = malloc(bytes)) != NULL) {
        memcpy(out, buf + skip, bytes);
    }
    free(buf);
    gdFsClose(gd);
    return out;
}

/* the sheet's texture slot, loaded if it isn't (the game frees all textures between its screens), or -1 */
static int sheet_slot(int i) {
    const Sheet* s = &SHEETS[i];
    int slot = FIRST_SLOT + i;
    NLthd thd;
    if (nl_tex[slot].loaded) {
        return slot;
    }
    if (missing[i] || (source[i] == NULL && (source[i] = sheet_read(s)) == NULL)) {
        missing[i] = 1;
        return -1;
    }
    memset(&thd, 0, sizeof thd);
    thd.width = (int16_t)s->width;
    thd.height = (int16_t)s->height;
    thd.type = s->type;
    thd.address = source[i];
    return nl_tex_load(&nl_tex[slot], &thd) ? slot : -1;
}

static const Glyph* in_style(const Style* st, char c) {
    int i;
    for (i = 0; i < st->count; i++) {
        if (st->glyph[i].c == c) {
            return &st->glyph[i];
        }
    }
    return NULL;
}

/* c's glyph, and the style it came from */
static const Glyph* find(int style, char c, const Style** from) {
    char other = c >= 'a' && c <= 'z' ? (char)(c - 32) : c >= 'A' && c <= 'Z' ? (char)(c + 32) : 0;
    while (style >= 0) {
        const Glyph* g = in_style(*from = &STYLES[style], c);
        if (g == NULL && other) {
            g = in_style(*from, other);
        }
        if (g != NULL) {
            return g;
        }
        style = STYLES[style].stand_in;
    }
    return NULL;
}

static float line(int style, float x, float y, float z, const char* str, float height, unsigned argb, int draw) {
    const float at = x;
    if (style < 0 || style >= MVC_FONT_COUNT) {
        return 0.0f;
    }
    for (; *str; str++) {
        const Style* from = NULL;
        const Glyph* g = *str == ' ' ? NULL : find(style, *str, &from);
        float k;
        int slot;
        Sprite a;
        if (g == NULL) {
            x += 0.45f * height;
            continue;
        }
        k = height / from->cap;
        if (draw && (slot = sheet_slot(g->sheet)) >= 0) {
            const Sheet* s = &SHEETS[g->sheet];
            memset(&a, 0, sizeof a);
            a.sprno = slot;
            a.x = x - g->left * k;
            a.y = y + height + g->dy * k;
            a.z = z;
            /* half a texel in, so that filtering doesn't reach the letters around it */
            a.u0 = (g->x + 0.5f) / s->width;
            a.v0 = (g->y + 0.5f) / s->height;
            a.u1 = (g->x + g->w - 0.5f) / s->width;
            a.v1 = (g->y + g->h - 0.5f) / s->height;
            a.zm_x = (float)g->w / s->width * k;
            a.zm_y = (float)g->h / s->height * k;
            a.trnsl = 1.0f;
            a.listType = -1;
            a.attr = 0x0005 | 0x1000 | 0x20000;    /* left and top, bilinear, coloured */
            a.base_color = (int32_t)argb;
            nlSprPut(&a);
        }
        x += (g->body + 2) * k;
    }
    return x - at;
}

float host_style_text(int style, float x, float y, float z, const char* str, float height, unsigned argb) {
    return line(style, x, y, z, str, height, argb, 1);
}

float host_style_width(int style, const char* str, float height) {
    return line(style, 0.0f, 0.0f, 0.0f, str, height, 0, 0);
}
