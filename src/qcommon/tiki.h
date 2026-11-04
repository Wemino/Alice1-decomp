#ifndef __TIKI_H__
#define __TIKI_H__

#include "qfiles.h"
#include "tr_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void	*TIKI_GetAnim( int index );
dtiki_t	*TIKI_GetTiki( int handle );
qboolean	TIKI_TikiHandleValid( int handle, const char *name );
void	TIKI_FreeTiki( int handle );
qboolean	TIKI_Alias_Add( int handle, const char *alias, const char *name, const char *parameters );
void	TIKI_Alias_Dump( int handle );
void	TIKI_Alias_Clear( int handle );
const char	*TIKI_Alias_FindRandom( int handle, const char *alias );
const char	*TIKI_Alias_FindDialog( int handle, const char *alias, int random, int entity_number );
void	TIKI_Alias_UpdateDialog( int handle, const char *alias, int number_of_times_played, byte been_played_this_loop, int last_time_played );
void	TIKI_Alias_AddActorDialog( int handle, const char *alias, int actor_number, int number_of_times_played, byte been_played_this_loop, int last_time_played );
void	*TIKI_Alias_GetList( int handle );
const char	*TIKI_NameForNum( int tikihandle );
int	TIKI_NumAnims( int handle );
int	TIKI_NumSurfaces( int handle );
int	TIKI_NumTags( int handle );
qboolean	TIKI_InitCommands_Server( int handle, tiki_cmd_t *tiki_cmd );
qboolean	TIKI_InitCommands_Client( int handle, tiki_cmd_t *tiki_cmd );
void	TIKI_CalculateBounds( int handle, float scale, vec3_t mins, vec3_t maxs );
float	TIKI_GlobalRadius( int handle );
const char	*TIKI_Anim_NameForNum( int handle, int animnum );
int	TIKI_Anim_NumForName( int handle, const char *name );
int	TIKI_Anim_Random( int handle, const char *name );
int	TIKI_Anim_Flags( int handle, int animnum );
qboolean	TIKI_Anim_HasServerCommands( int handle, int animnum );
qboolean	TIKI_Anim_HasClientCommands( int handle, int animnum );
int	TIKI_Anim_CrossblendTime( int handle, int animnum );
qboolean	TIKI_Frame_Commands_Server( int handle, int animnum, int framenum, tiki_cmd_t *tiki_cmd );
qboolean	TIKI_Frame_Commands_Client( int handle, int animnum, int framenum, tiki_cmd_t *tiki_cmd );
int	TIKI_Surface_NameToNum( int handle, const char *name );
const char	*TIKI_Surface_NumToName( int handle, int num );
float	TIKI_Surface_DamageMultiplier( int handle, int num );
int	TIKI_Surface_Flags( int handle, int num );
int	TIKI_Surface_NumSkins( int handle, int num );
int	TIKI_Tag_NameToNum( int handle, const char *name );
const char	*TIKI_Tag_NumToName( int handle, int num );
void	TIKI_ModelList( void );
void	TIKI_FreeLevelData( void );
int	TIKI_RegisterTiki( const char *path );
int	TIKI_Anim_NumFrames( int handle, int animnum );
float	TIKI_Anim_Time( int handle, int animnum );
void	TIKI_Anim_Delta( int handle, int animnum, vec3_t delta );
void	TIKI_Anim_AbsoluteDelta( int handle, int animnum, vec3_t delta );
void	TIKI_Frame_Delta( int handle, int animnum, int framenum, vec3_t delta );
float	TIKI_Frame_Time( int handle, int animnum, int framenum );
float	TIKI_Frame_Radius( int handle, int animnum, int framenum );
void	TIKI_Frame_Bounds( int handle, int animnum, int framenum, float scale, vec3_t mins, vec3_t maxs );
orientation_t	TIKI_Tag_OrientationEx( int handle, int anim, int frame, int tagnum, float scale, bonemod_t *bone_controllers, int crossblend_anim, int crossblend_frame, float crossblend_lerp, qboolean uselegs, qboolean usetorso, int torso_anim, int torso_frame, int torso_crossblend_anim, int torso_crossblend_frame, float torso_crossblend_lerp );
orientation_t	TIKI_Tag_Orientation( int handle, int anim, int frame, int tagnum, float scale, bonemod_t *bone_controllers );
orientation_t	TIKI_Tag_NamedOrientation( int handle, int anim, int frame, float scale, const char *tagname, bonemod_t *bone_controllers );
orientation_t	TIKI_Tag_LerpOrientation( int handle, refEntity_t *model, int tagnum );
void	TIKI_ModelInfo( int handle );
void	TIKI_CacheAll( void );

#ifdef __cplusplus
	}
#endif

#endif
