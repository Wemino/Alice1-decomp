#include "uiwidget3d.h"
#include "cl_ui.h"
#include "ui_init.h"
#include "qfiles.h"
#include "uiwindowmanager.h"
static refdef_t setupRefdef( float x, float y, float w, float h, float fov ) {
	refdef_t refdef;

	memset( &refdef, 0, sizeof( refdef ) );
	refdef.rdflags = RDF_NOWORLDMODEL;
	AxisClear( refdef.viewaxis );
	refdef.fov_x = fov;
	refdef.fov_y = fov;
	refdef.x = (int)x;
	refdef.y = (int)y;
	refdef.width = (int)w;
	refdef.height = (int)h;
	refdef.time = uii.GetRealTime();
	uii.ClearScene();
	return refdef;
}


UIWidget3D::UIWidget3D() {
	m_posX = 0;
	m_posY = 0;
	m_width = 64.0f;
	m_playerStat = -1;
	m_height = 64.0f;
	m_scale = 1.0f;
	m_angles[PITCH] = 0;
	m_angles[YAW] = 0;
	m_angles[ROLL] = 0;
	m_animname = "idle";
	m_animTime = 0;
	m_animFrame = 0;
	m_startFrame = 0;
	m_numFrames = 1;
	m_noInput = true;
	m_oldAnimName = "";
	m_crossblendLerp = 1.0f;
	m_crossblendTime = 1.0f;
	m_crossblendFrame = 0;
	m_yaw = 0;
}

void UIWidget3D::setAnim( const char *anim, bool loop, float yaw ) {
	int frame;
	int tiki;
	int animnum;

	m_crossblendLerp = 0;
	frame = (int)m_animFrame;
	m_animFrame = 0;
	m_oldYaw = m_yaw;
	m_yaw = yaw;
	m_crossblendFrame = ( frame - 1 < 0 ) ? 0 : frame - 1;
	m_animLoop = loop;
	m_oldAnimName = m_animname;
	m_animname = anim;
	tiki = uii.GetHandle( uii.RegisterModel( m_modelname.c_str() ) );
	animnum = uii.TIKI_Anim_NumForName( tiki, m_animname.c_str() );
	m_numFrames = uii.TIKI_Anim_NumFrames( tiki, animnum );
}

Event EV_UIWidget3D_SetAnim
	(
	"setanim",
	EV_DEFAULT,
	"s",
	"string",
	"animnameSets animation"
	);

Event EV_UIAlice3D_SetTitleBar( "settitlebar", EV_DEFAULT, "s", "shader", "Sets title bar" );

CLASS_DECLARATION( UIWidget, UIWidget3D, NULL ) {
	{ &EV_UIWidget3D_SetAnim, &UIWidget3D::setAnimEvent },
	{ NULL, NULL }
};
void UIWidget3D::setPos( float x, float y ) {
	m_posX = x;
	m_posY = y;
}

void UIWidget3D::setSize( float width, float height ) {
	m_width = width;
	m_height = height;
}

void UIWidget3D::setAngles( vec3_t angles ) {
	VectorCopy( angles, m_angles );
}

void UIWidget3D::setModelName( const char *name ) {
	m_modelname = name;
}

void UIWidget3D::setPlayerStat( int stat ) {
	m_playerStat = stat;
}

void UIWidget3D::setWidgetType( int type ) {
	m_widgetType = type;
}

void UIWidget3D::setScale( float scale ) {
	m_scale = scale;
}

void UIWidget3D::setRange( float min, float max ) {
	m_rangeMin = min;
	m_rangeMax = max;
}

int UIWidget3D::DrawModel( float *offset, float *angles, const char *animname, int animframe, float fov, float tanHalfFov, float *lightoffset, float *lightcolor, float intensity ) {
	int    hmodel;
	vec3_t mins, maxs;
	vec3_t pos;
	float  size;
	float  x;
	float  y;

	hmodel = uii.RegisterModel( m_modelname.c_str() );
	uii.ModelBounds( hmodel, mins, maxs );

	pos[2] = ( mins[2] + maxs[2] ) * -0.5;
	pos[1] = ( mins[1] + maxs[1] ) * 0.5;

	size = max( maxs[1] - mins[1], maxs[2] - mins[2] );
	size = max( size, maxs[0] - mins[0] );

	pos[0] = 0.5 * m_scale * size / tanHalfFov;

	x = UI_GetWidthScale() * m_posX;
	y = uii.vidHeight / 480.0 * m_posY;
	if ( m_posX > 0 ) {
		x += UI_GetWidthOffset() * 2;
	} else if ( !m_posX ) {
		x += UI_GetWidthOffset();
	}

	if ( uii.wideScreen && UI_GetCvarInt( "ui_consolehud", 0 ) ) {
		if ( m_posX > 0 ) {
			x -= uii.vidWidth / 17.0 * uii.vidWidth * 9.0 / ( uii.vidHeight * 16.0 );
		} else if ( m_posX < 0 ) {
			x += uii.vidWidth / 17.0 * uii.vidWidth * 9.0 / ( uii.vidHeight * 16.0 );
		}
		y -= uii.vidHeight / 10.0;
	}

	return uii.DrawModel( x, y,
		UI_GetWidthScale() * 640.0, uii.vidHeight, hmodel, pos, offset, vec3_origin,
		angles, animname, animframe, lightoffset, lightcolor, intensity, 1.0, fov );
}


UIAlice3D::UIAlice3D() {
	m_thunderTimer = 0;
	m_thunderIndex = 0;
}

const char *idles[] = { "idle_stand_rocktoes" };
int         idleCount = sizeof( idles ) / sizeof( idles[0] );
int         idleNum;

void UIAlice3D::setTitleBar( Event *ev ) {
	UIWidget *titlebar;

	titlebar = findSibling( "TitleBar" );
	if ( titlebar ) {
		titlebar->m_material = uWinMan.RegisterShader( ev->GetString( 1 ) );
	}
}

void UIAlice3D::Draw( void ) {
	vec3_t   offset;
	vec3_t   mins, maxs;
	vec3_t   origin;
	vec3_t   lightorg;
	refdef_t refdef;
	int      hmodel;
	int      time;
	float    size;
	float    frame;
	float    flash;

	offset[0] = 0;
	offset[1] = -29;
	offset[2] = -43;

	time = uii.GetRealTime();
	m_angles[PITCH] = 0;
	m_angles[YAW] = m_crossblendLerp * m_yaw + 180.0 + ( 1.0 - m_crossblendLerp ) * m_oldYaw;
	m_angles[ROLL] = 0;

	hmodel = uii.RegisterModel( m_modelname.c_str() );
	uii.ModelBounds( hmodel, mins, maxs );

	origin[2] = ( mins[2] + maxs[2] ) * -0.5;
	origin[1] = ( mins[1] + maxs[1] ) * 0.5;

	size = max( maxs[1] - mins[1], maxs[2] - mins[2] );
	size = max( size, maxs[0] - mins[0] );

	origin[0] = 0.5 * m_scale * size / 0.268f;

	frame = uii.GetFrameTime() / 1000.0 * 20.0 + m_animFrame;
	m_animFrame = frame;
	if ( (double)m_numFrames <= frame ) {
		if ( m_animLoop ) {
			m_animFrame = 0;
		} else {
			idleNum = ( idleNum + 1 ) % idleCount;
			setAnim( idles[idleNum], true, m_yaw );
		}
	}

	refdef = setupRefdef( UI_GetWidthOffset(), 0, UI_GetWidthScale() * 640.0, uii.vidHeight, 30.0 );

	lightorg[0] = origin[0] + 250.0;
	lightorg[1] = origin[1] - 300.0;
	lightorg[2] = origin[2] - 200.0;
	uii.AddLightToScene( lightorg, sin( time * 6.28318 / 1000.0 * 0.5 ) * 300.0 + 1000.0, 0.972, 0.972, 0.824, 0 );

	flash = uii.Noise( 0.0, 0.0, 0.0, (float)time / 1000.0 * 3.0 ) * 4000.0;
	if ( flash > 2000.0 && m_thunderTimer <= 0 ) {
		uii.StartLocalSound( ( str( "sound/ui/thunder_" ) + ( m_thunderIndex + 1 ) + ".wav" ).c_str() );
		m_thunderTimer = 5000;
		m_thunderIndex = ( m_thunderIndex + 1 ) % 3;
	}

	m_thunderTimer -= uii.GetFrameTime();
	lightorg[0] = origin[0] - 250.0;
	lightorg[1] = origin[1] + 300.0;
	lightorg[2] = origin[2] - 200.0;
	uii.AddLightToScene( lightorg, flash, 0.972, 0.972, 0.824, 0 );

	Draw3DModel( origin, hmodel, vec3_origin, offset );
	uii.RenderScene( &refdef );

	if ( m_crossblendLerp < 1.0 ) {
		m_crossblendLerp = min( uii.GetFrameTime() / 1000.0 * 20.0 * 0.2 + m_crossblendLerp, 1.0 );
	}
}

void UIWidget3D::setAnimEvent( Event *ev ) {
	setAnim( ev->GetString( 1 ), false, 0 );
}

void UIWidget3D::Draw( void ) {
	m_angles[PITCH] = 0;
	m_angles[YAW] = 180.0f;
	m_angles[ROLL] = 0;
	m_animFrame = 0;

	DrawModel( vec3_origin, m_angles, m_animname.c_str(), 0, 30.0f, 0.268f, NULL, NULL, 0 );
}

CLASS_DECLARATION( UIWidget3D, UIAlice3D, NULL ) {
	{ &EV_UIAlice3D_SetTitleBar, &UIAlice3D::setTitleBar },
	{ NULL, NULL }
};
int UIAlice3D::Draw3DModel( float *origin, int hmodel, float *offset, float *delta ) {
	refEntity_t ent;
	int         tiki;
	vec3_t      tmp;
	int         anim;
	int         surfnum;
	float       ratio;
	float       yaw;
	float       pitch;

	memset( &ent, 0, sizeof( ent ) );
	tiki = uii.GetHandle( hmodel );

	AnglesToAxis( m_angles, ent.axis );

	VectorScale( ent.axis[0], offset[0], tmp );
	VectorMA( tmp, offset[1], ent.axis[1], tmp );
	VectorMA( tmp, offset[2], ent.axis[2], tmp );

	VectorAdd( origin, delta, origin );
	VectorAdd( origin, tmp, ent.origin );

	ent.hModel = hmodel;
	ent.uselegs = qtrue;
	ent.scale = 1.0;
	ent.crossblend_lerp = -1.0;
	ent.shaderTime = uii.GetRealTime() / 1000.0;

	if ( m_animname.length() ) {
		ent.anim = ent.oldanim = uii.TIKI_Anim_NumForName( tiki, m_animname.c_str() );
		ent.frame = (short)m_animFrame;
		if ( (int)m_animFrame - 1 > 0 ) {
			ent.oldframe = (short)( (int)m_animFrame - 1 );
		} else {
			ent.oldframe = 0;
		}
		ent.backlerp = 1.0 - ( m_animFrame - (int)m_animFrame );
	}

	if ( m_oldAnimName.length() ) {
		anim = uii.TIKI_Anim_NumForName( tiki, m_oldAnimName.c_str() );
		if ( m_crossblendFrame < uii.TIKI_Anim_NumFrames( tiki, anim ) ) {
			ent.crossblend_backlerp = m_crossblendLerp;
			ent.crossblend_anim = anim;
			ent.crossblend_frame = (short)m_crossblendFrame;
			ent.crossblend_lerp = m_crossblendLerp;
		}
	}

	VectorCopy( ent.origin, ent.oldorigin );
	ent.useAngles = qtrue;

	ratio = ( uii.mouseX - UI_GetWidthOffset() ) / ( UI_GetWidthScale() * 640.0 );
	if ( ratio < 0 ) {
		ratio = 0;
	} else if ( ratio > 1 ) {
		ratio = 1;
	}
	yaw = ( 1.0 - ratio - 0.2 ) * -45.0;
	ratio = (float)uii.mouseY / uii.vidHeight;
	pitch = -45.0 * ( 1.0 - ratio - 0.5 );
	ent.bonemod[0].tag = uii.TIKI_Tag_NameToNum( tiki, "Bip01 Head" );
	ent.bonemod[0].angles[PITCH] = pitch;
	ent.bonemod[0].angles[YAW] = yaw;
	ent.bonemod[0].angles[ROLL] = 0;
	EulerToQuat( ent.bonemod[0].angles, ent.bonemod[0].quat );
	ent.bonemod[0].scale = 1.0;

	surfnum = uii.TIKI_Surface_NameToNum( tiki, "material1" );

	if ( uii.GetRealTime() % 5000 < 100 ) {
		ent.surfaces[surfnum] |= MDL_SURFACE_SKINOFFSET_BIT0;
	} else {
		ent.surfaces[surfnum] &= ~MDL_SURFACE_SKINOFFSET_BIT0;
	}

	return uii.AddRefEntityToScene( &ent );
}

