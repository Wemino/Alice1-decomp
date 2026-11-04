#ifndef __UIWIDGET3D_H__
#define __UIWIDGET3D_H__

#include "uiwidget.h"

typedef struct
{
	const char *( *GetMapTitle )( const char *mapname );
	void ( *AddFileToList )( const char *name );
	void ( *ResolutionChanged )( void );
	void ( *Init )( void );
	void ( *Shutdown )( void );
	int ( *GetZoneForLocalName )( const char *name );
	qhandle_t ( *RegisterShaderNoMip )( const char *name );
	qhandle_t ( *RefreshShaderNoMip )( const char *name );
	void ( *Set2DWindow )( int x, int y, int w, int h, float left, float right, float bottom, float top, float n, float f );
	void ( *SetFull2DWindow )( qboolean bEnable );
	void ( *SetColor )( const float *rgba );
	void ( *Scissor )( int x, int y, int w, int h );
	void ( *DrawPicStretched )( float x, float y, float w, float h, float s1, float t1, float s2, float t2, qhandle_t hShader, bool nonscaled );
	void ( *DrawPicTiled )( float x, float y, float w, float h, qhandle_t hShader, bool nonscaled );
	fontheader_t *( *LoadFont )( const char *name );
	void ( *DrawString )( fontheader_t *font, const char *text, float x, float y, float angle, float hspacing, float vspacing, float scalex, float scaley, int maxlen );
	void ( *DrawBox )( float x, float y, float w, float h );
	int ( *GetShaderWidth )( qhandle_t hShader );
	int ( *GetShaderHeight )( qhandle_t hShader );
	void ( *PickFile )( const char *filename, Listener *listener, Event *ev );
	void ( *ListFiles )( const char *filespec );
	int ( *ReadFile )( const char *qpath, char **buffer, int quiet );
	void ( *FreeFile )( void *buffer );
	void ( *WriteTextFile )( const char *qpath, const void *buffer, int size );
	int ( *RegisterSound )( const char *name );
	void ( *StartLocalSound )( const char *sound );
	qboolean ( *Alias_Add )( const char *alias, const char *name, const char *parameters );
	const char *( *Alias_FindRandom )( const char *alias );
	const char *( *Cvar_Get )( const char *name, const char *defval );
	cvar_t *( *Cvar_Find )( const char *var_name );
	void ( *Cvar_Set )( const char *var_name, const char *value );
	void ( *Cvar_Reset )( const char *var_name );
	void ( *Cbuf_AddText )( const char *text );
	void ( *Printf )( const char *fmt, ... );
	void ( *Error )( int level, const char *fmt, ... );
	void ( *DPrintf )( const char *fmt, ... );
	int ( *Milliseconds )( void );
	qboolean ( *IsKeyDown )( int key );
	char *( *GetClipboard )( void );
	void ( *SetClipboard )( const char *text );
	char *( *CompleteCommandByNumber )( const char *partial, int number );
	char *( *CompleteVariableByNumber )( const char *partial, int number );
	void ( *WantsKeyboard )( void );
	const char *( *TranslateWidgetName )( const char *name );
	const char *( *GetKeynameForCommand )( const char *command );
	char *( *Key_GetBinding )( int keynum );
	void ( *Key_SetBinding )( int keynum, const char *binding );
	void ( *GetKeysForCommand )( const char *command, int *key1, int *key2 );
	char *( *KeynumToString )( int keynum );
	int ( *GetHandle )( qhandle_t handle );
	int ( *TIKI_Tag_NameToNum )( int handle, const char *name );
	int ( *TIKI_Anim_NumForName )( int handle, const char *name );
	int ( *TIKI_Anim_NumFrames )( int handle, int animnum );
	float ( *TIKI_Anim_Time )( int handle, int animnum );
	int ( *TIKI_Surface_NameToNum )( int handle, const char *name );
	void ( *ClearScene )( void );
	void ( *RenderScene )( const refdef_t *fd );
	int ( *AddRefEntityToScene )( refEntity_t *ent );
	void ( *AddLightToScene )( const vec3_t org, float intensity, float r, float g, float b, int type );
	qhandle_t ( *RefreshStaticShaderNoMip )( const char *name, const char *newimage );
	float ( *Noise )( float x, float y, float z, float t );
	int ( *RegisterModel )( const char *name );
	void ( *ModelBounds )( int hmodel, vec3_t mins, vec3_t maxs );
	int ( *DrawModel )( float x, float y, float width, float height, int hmodel, vec3_t origin, float *offset, float *delta, float *angles, const char *animname, int frame, float *lightoffset, float *lightcolor, float intensity, float scale, float fov );
	int ( *GetFrameTime )( void );
	int ( *GetRealTime )( void );
	qboolean ( *IsPlayerAlive )( void );
	UIReggedMaterial *( *GetStaticMap )( unsigned int index, const char *name );
	void ( *FlushStaticMaps )( void );
	const char *( *GetMapLongName )( const char *mapname );
	int      realtime;
	int      wideScreen;
	int      vidWidth;
	int      vidHeight;
	int      mouseX;
	int      mouseY;
	int      mouseButtons;
	qboolean guiMouse;
} uiimport_t;

extern uiimport_t uii;

class UIWidget3D : public UIWidget {
protected:
	int    m_widgetType;
	str    m_modelname;
	str    m_animname;
	str    m_oldAnimName;
	float  m_posX;
	float  m_posY;
	float  m_width;
	float  m_height;
	float  m_scale;
	vec3_t m_angles;
	int    m_playerStat;
	float  m_rangeMin;
	float  m_rangeMax;
	int    m_startFrame;
	int    m_numFrames;
	float  m_animTime;
	float  m_animRate;
	float  m_animFrame;
	bool   m_animLoop;
	float  m_yaw;
	float  m_oldYaw;
	float  m_crossblendLerp;
	float  m_crossblendTime;
	int    m_crossblendFrame;

public:
	UIWidget3D();
	CLASS_PROTOTYPE( UIWidget3D );

	virtual void Draw( void );

	void setModelName( const char *name );
	void setPos( float x, float y );
	void setPlayerStat( int stat );
	void setWidgetType( int type );
	void setScale( float scale );
	void setSize( float width, float height );
	void setAngles( vec3_t angles );
	void setRange( float min, float max );
	void setAnim( const char *anim, bool loop, float yaw );
	void setAnimEvent( Event *ev );
	int  DrawModel( float *offset, float *angles, const char *animname, int animframe, float fov, float tanHalfFov, float *lightoffset, float *lightcolor, float intensity );
};

class UIAlice3D : public UIWidget3D {
public:
	UIAlice3D();
	int  Draw3DModel( float *origin, int hmodel, float *offset, float *delta );
	void setTitleBar( Event *ev );
	CLASS_PROTOTYPE( UIAlice3D );

	virtual void Draw( void );

	vec3_t m_origin;
	vec3_t m_offset;
	vec3_t m_angles;
	vec4_t m_color;
	int    m_thunderTimer;
	int    m_thunderIndex;
};

#endif
