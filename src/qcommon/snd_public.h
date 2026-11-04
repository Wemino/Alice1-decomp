#ifndef __SND_PUBLIC_H__
#define __SND_PUBLIC_H__

void S_Init( int full );
void S_Shutdown( qboolean freeSounds );

// if origin is NULL, the sound will be dynamically sourced from the entity
void S_StartSound( vec3_t origin, int entnum, int entchannel, int sfxHandle, float volume, float min_dist );
void S_StartLocalSound( const char *sound );
void S_StopSound( int entnum, int channel );

// stop all sounds and the background track
void S_StopAllSounds( qboolean stopMusic );

// all continuous looping sounds must be added before calling S_Update
void S_ClearLoopingSounds( void );
void S_AddLoopingSound( const vec3_t origin, const vec3_t velocity, int sfxHandle, float volume, float min_dist );

// recompute the reletive volumes for all running sounds
// reletive to the given entityNum / orientation
void S_Respatialize( int entityNum, vec3_t origin, vec3_t axis[3] );

// let the sound system know where an entity currently is
void S_UpdateEntity( int entityNum, const vec3_t origin, const vec3_t velocity, qboolean use_listener );

void S_Update( void );

void S_BeginRegistration( void );

int S_RegisterSound( const char *name );
void S_EndRegistration( void );
int S_RegisterSong( const char *name );

void S_SetReverb( int roomType, float level );
void S_SetGlobalAmbientVolumeLevel( float volume );
void S_FadeSound( float time );
void S_MILES_ReleaseMP3Memory( void );
qboolean S_MILES_Preload_MP3File( const char *name );
qboolean S_MILES_Play_LoadedMP3( int loop );
qboolean S_NeedFullRestart( void );

void MUSIC_SongEnded( void );
void MUSIC_UpdateVolume( float volume, float fade_time );
qboolean MUSIC_Playing( void );
int MUSIC_FindSong( const char *name );
void MUSIC_RegisterSongs( void );
void MUSIC_UpdateMood( int current, int fallback );
void MUSIC_FreeAllSongs( void );
int MUSIC_LoadSoundtrackFile( const char *name );
int MUSIC_CurrentSongChannel( void );
void MUSIC_NewSoundtrack( const char *name );

void MUSIC_StopChannel( int channel );
qboolean MUSIC_PlaySong( const char *name );
void MUSIC_UpdateMusicVolumes( void );
void MUSIC_CheckForStoppedSongs( void );

#endif
