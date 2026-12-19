/* The fog (fog.c). */
#ifndef FOG_H
#define FOG_H

extern void fog_init();	/* sys_task passes it an argument it doesn't read */
extern void fog_set( void );
extern void fog_disp( void );

#endif
