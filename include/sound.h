/* The sound requests (sound.c): songs, streams and volumes, and the players' voices and sound
   effects. */
#ifndef SOUND_H
#define SOUND_H

#include "pl_work.h"

/* both targets have all of these. The board plays a scene's song with song_req and a
   stage's stream with the stream calls; the disc streams both (stream_req, s3l_fade_in_set, stream_start) */
extern void s3l_fade_out_set( Uint8 spd );
extern void s3l_fade_in_set( Uint8 spd );
extern void stream_req( Sint8 no );
extern void stream_start( void );
extern void stream_stop( void );
extern void na_req( Uint8 no );
extern void song_req( Uint8 no );
/* a scene's own music: the board's song, or on the disc the stream that takes its place */
#ifdef TARGET_DC
#define scene_song_req( song, stream )	( stream_req( stream ), s3l_fade_in_set( 1 ), stream_start() )
#else
#define scene_song_req( song, stream )	song_req( song )
#endif
extern void sound_all_off( void );
extern void se_all_off( void );
extern void se_vol_down( Uint16 pack, Uint8 spd );
extern void se_vol_up( Uint16 pack, Uint8 spd );
extern void fade_out_set( Uint16 pack, Uint8 spd );
extern void staff_se_req( Uint8 no );
extern void staff_sound_load( void );

/* the players' voices and sound effects */
extern void cg_se_req( PLAYER_WORK *pl_w );
extern void pl_se_req( PLAYER_WORK *pl_w, Uint8 no );
extern void pl_voice_req( PLAYER_WORK *pl_w, Uint8 no );
extern void pl04_voice_req( PLAYER_WORK *ew, PLAYER_WORK *pl_w, Uint8 no );
extern void catch_se_req( PLAYER_WORK *pl_w );
extern void hit_se_req( PLAYER_WORK *pl_w, Uint8 no );
extern void fall_se_req( PLAYER_WORK *pl_w );
extern void nage_se_req( PLAYER_WORK *pl_w );
extern void down_se_req( PLAYER_WORK *pl_w );
extern void land_se_req( PLAYER_WORK *pl_w );
extern void sjump_se_req( PLAYER_WORK *pl_w );
extern void pl19_voice_req( PLAYER_WORK *pl_w, Uint8 no );

#endif
