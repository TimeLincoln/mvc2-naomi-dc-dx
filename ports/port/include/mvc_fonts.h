/*
 * mvc_fonts.h  Text in the game's own lettering, one function for each style found on the disc (Dreamcast mode).
 * The letters are read from the disc's files when first drawn; a disc without them draws nothing.
 */
#ifndef MVC_FONTS_H
#define MVC_FONTS_H

enum {
    MVC_FONT_BOLD,      /* white, black outline: the score ranking's alphabet */
    MVC_FONT_YELLOW,    /* the same in yellow */
    MVC_FONT_MENU,      /* the mode and training menus' labels */
    MVC_FONT_TEXT,      /* the messages' sentences: black, white outline, both cases */
    MVC_FONT_NARROW,    /* the option screen's condensed labels */
    MVC_FONT_LARGE,     /* the attract mode's "game features" letters */
    MVC_FONT_PINK,      /* the fight's pink digits */
    MVC_FONT_SQUARE,    /* the fight's square white digits */
    MVC_FONT_SELECT,    /* "SELECT YOUR HEROES!" */
    MVC_FONT_COUNT
};

/* str's capitals height pixels high, their tops at y, from x. argb tints (0xffffffff: as drawn on the disc). A
   style without a letter takes the other case's, then its stand-in style's, then leaves a space. z: as the game's
   sprites, the smaller the nearer (its own text: 0.95). Returns the line's width. */
float host_style_text(int style, float x, float y, float z, const char* str, float height, unsigned argb);
float host_style_width(int style, const char* str, float height);

#endif
