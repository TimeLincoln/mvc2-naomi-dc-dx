/* Messages on the screen (message.c): lines of text and sprite words. */
#ifndef MESSAGE_H
#define MESSAGE_H

#include "scr.h"

extern void mes_puts( const MES_WORK *mw );
extern void mes_font_disp( const MES_WORK *mw );
extern void spr_mes_put( int sprno, int no );
extern void pts_get_disp( int side, int pts );
extern void spr_num_disp( int a, int b );
extern void spr_mark_disp( void );

#endif
