/* The frame's late work (sys_trans.c): routines, and lines of text, queued to run after the scene
   is drawn. */
#ifndef SYS_TRANS_H
#define SYS_TRANS_H

#include "types.h"

extern void SysTransSet( void ( *func )( void ) );
extern void STrPrint( Uint8 x, Uint8 y, Uint8 col, const char *fmt, ... );

#endif
