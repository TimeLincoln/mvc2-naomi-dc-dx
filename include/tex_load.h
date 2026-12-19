/* The loads of the players' data and pictures and of each scene's textures (tex_load.c), with
   thd_load.c's load of a file of textures. */
#ifndef TEX_LOAD_H
#define TEX_LOAD_H

extern void TexLoad( int no );
extern void tex_dummy_0();	/* s_play passes it a work and its number, which it doesn't read */
extern void rand_pic_load( void );	/* the home game's pictures (empty on the board) */
extern void rand_pic_set( void );
extern void ask_file_load( void );
extern void keyboard_tex_load( void );
extern void keyboard_tex_set( void );
extern int thd_file_load( int no, void *adrs );

#endif
