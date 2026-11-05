/*
** WIN_GAMMA.C
*/
#include "tr_local.h"
#include "glw_win.h"

static unsigned short s_oldHardwareGamma[3][256];
int g_bIsBigSuspended;

static byte		s_gammaRamp[256][3];
static qboolean	s_gammaRampModified;
static GLuint	s_gammaRampImage;
static GLuint	s_gammaFrameImage;
static GLuint	s_gammaFramebuffer;
static GLuint	s_gammaProgram;

static const char s_gammaProgramText[] =
	"!!ARBfp1.0\n"
	"TEMP frame;\n"
	"TEX frame, fragment.texcoord[0], texture[0], 2D;\n"
	"TEX result.color.x, frame.x, texture[1], 1D;\n"
	"TEX result.color.y, frame.y, texture[1], 1D;\n"
	"TEX result.color.z, frame.z, texture[1], 1D;\n"
	"MOV result.color.w, frame.w;\n"
	"END\n";

static void ( APIENTRY * qglGenFramebuffers )( GLsizei n, GLuint *framebuffers );
static void ( APIENTRY * qglBindFramebuffer )( GLenum target, GLuint framebuffer );
static void ( APIENTRY * qglFramebufferTexture2D )( GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level );
static GLenum ( APIENTRY * qglCheckFramebufferStatus )( GLenum target );
static void ( APIENTRY * qglBlitFramebuffer )( GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter );
static void ( APIENTRY * qglGenProgramsARB )( GLsizei n, GLuint *programs );
static void ( APIENTRY * qglBindProgramARB )( GLenum target, GLuint program );
static void ( APIENTRY * qglProgramStringARB )( GLenum target, GLenum format, GLsizei len, const GLvoid *string );

/*
** WG_InitGammaProgram
*/
static qboolean WG_InitGammaProgram( void )
{
	const char	*extensions;
	GLenum		status;

	s_gammaProgram = 0;

	extensions = qglGetString( GL_EXTENSIONS );
	if ( !qglActiveTextureARB || !strstr( extensions, "GL_ARB_framebuffer_object" ) || !strstr( extensions, "GL_ARB_fragment_program" ) )
	{
		return qfalse;
	}

	qglGenFramebuffers = ( void ( APIENTRY * )( GLsizei, GLuint * ) ) qwglGetProcAddress( "glGenFramebuffers" );
	qglBindFramebuffer = ( void ( APIENTRY * )( GLenum, GLuint ) ) qwglGetProcAddress( "glBindFramebuffer" );
	qglFramebufferTexture2D = ( void ( APIENTRY * )( GLenum, GLenum, GLenum, GLuint, GLint ) ) qwglGetProcAddress( "glFramebufferTexture2D" );
	qglCheckFramebufferStatus = ( GLenum ( APIENTRY * )( GLenum ) ) qwglGetProcAddress( "glCheckFramebufferStatus" );
	qglBlitFramebuffer = ( void ( APIENTRY * )( GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum ) ) qwglGetProcAddress( "glBlitFramebuffer" );
	qglGenProgramsARB = ( void ( APIENTRY * )( GLsizei, GLuint * ) ) qwglGetProcAddress( "glGenProgramsARB" );
	qglBindProgramARB = ( void ( APIENTRY * )( GLenum, GLuint ) ) qwglGetProcAddress( "glBindProgramARB" );
	qglProgramStringARB = ( void ( APIENTRY * )( GLenum, GLenum, GLsizei, const GLvoid * ) ) qwglGetProcAddress( "glProgramStringARB" );

	qglGenTextures( 1, &s_gammaFrameImage );
	qglBindTexture( GL_TEXTURE_2D, s_gammaFrameImage );
	qglTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST );
	qglTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST );
	qglTexImage2D( GL_TEXTURE_2D, 0, GL_RGB8, glConfig.vidWidth, glConfig.vidHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL );
	qglBindTexture( GL_TEXTURE_2D, 0 );

	qglGenTextures( 1, &s_gammaRampImage );
	qglBindTexture( GL_TEXTURE_1D, s_gammaRampImage );
	qglTexParameteri( GL_TEXTURE_1D, GL_TEXTURE_MIN_FILTER, GL_NEAREST );
	qglTexParameteri( GL_TEXTURE_1D, GL_TEXTURE_MAG_FILTER, GL_NEAREST );
	qglTexParameteri( GL_TEXTURE_1D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE );
	qglBindTexture( GL_TEXTURE_1D, 0 );

	qglGenFramebuffers( 1, &s_gammaFramebuffer );
	qglBindFramebuffer( GL_FRAMEBUFFER, s_gammaFramebuffer );
	qglFramebufferTexture2D( GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, s_gammaFrameImage, 0 );
	status = qglCheckFramebufferStatus( GL_FRAMEBUFFER );
	qglBindFramebuffer( GL_FRAMEBUFFER, 0 );

	qglGenProgramsARB( 1, &s_gammaProgram );
	qglBindProgramARB( GL_FRAGMENT_PROGRAM_ARB, s_gammaProgram );
	qglProgramStringARB( GL_FRAGMENT_PROGRAM_ARB, GL_PROGRAM_FORMAT_ASCII_ARB, strlen( s_gammaProgramText ), s_gammaProgramText );
	qglBindProgramARB( GL_FRAGMENT_PROGRAM_ARB, 0 );

	if ( status != GL_FRAMEBUFFER_COMPLETE || qglGetError() != GL_NO_ERROR )
	{
		s_gammaProgram = 0;
		return qfalse;
	}

	return qtrue;
}

/*
** WG_CheckHardwareGamma
**
** Determines if the underlying hardware supports the Win32 gamma correction API.
*/
void WG_CheckHardwareGamma( void )
{
	HDC			hDC;

	glConfig.deviceSupportsGamma = qfalse;

	if ( qwglSetDeviceGammaRamp3DFX )
	{
		glConfig.deviceSupportsGamma = qtrue;

		hDC = GetDC( GetDesktopWindow() );
		glConfig.deviceSupportsGamma = qwglGetDeviceGammaRamp3DFX( hDC, s_oldHardwareGamma );
		ReleaseDC( GetDesktopWindow(), hDC );

		return;
	}

	// non-3Dfx standalone drivers don't support gamma changes, period
	if ( glConfig.driverType == GLDRV_STANDALONE )
	{
		return;
	}

	if ( !r_ignorehwgamma->integer )
	{
		glConfig.deviceSupportsGamma = WG_InitGammaProgram();

		if ( glConfig.deviceSupportsGamma && r_overBrightBits->integer )
		{
			qglTextureEnvCombineExists = 0;
		}
	}
}

/*
void mapGammaMax( void ) {
	int		i, j;
	unsigned short table[3][256];

	// try to figure out what win2k will let us get away with setting
	for ( i = 0 ; i < 256 ; i++ ) {
		if ( i >= 128 ) {
			table[0][i] = table[1][i] = table[2][i] = 0xffff;
		} else {
			table[0][i] = table[1][i] = table[2][i] = i<<9;
		}
	}

	for ( i = 0 ; i < 128 ; i++ ) {
		for ( j = i*2 ; j < 255 ; j++ ) {
			table[0][i] = table[1][i] = table[2][i] = j<<8;
			if ( !SetDeviceGammaRamp( glw_state.hDC, table ) ) {
				break;
			}
		}
		table[0][i] = table[1][i] = table[2][i] = i<<9;
		Com_Printf( "index %i max: %i\n", i, j-1 );
	}
}
*/

/*
** GLimp_SetGamma
**
** This routine should only be called if glConfig.deviceSupportsGamma is TRUE
*/
void GLimp_SetGamma( unsigned char red[256], unsigned char green[256], unsigned char blue[256] ) {
	unsigned short table[3][256];
	int		i;

	if ( !glConfig.deviceSupportsGamma || r_ignorehwgamma->integer || !glw_state.hDC ) {
		return;
	}

//mapGammaMax();

	for ( i = 0; i < 256; i++ ) {
		table[0][i] = ( ( ( unsigned short ) red[i] ) << 8 ) | red[i];
		table[1][i] = ( ( ( unsigned short ) green[i] ) << 8 ) | green[i];
		table[2][i] = ( ( ( unsigned short ) blue[i] ) << 8 ) | blue[i];
	}

	if ( qwglSetDeviceGammaRamp3DFX )
	{
		qwglSetDeviceGammaRamp3DFX( glw_state.hDC, table );
	}
	else
	{
		for ( i = 0; i < 256; i++ ) {
			s_gammaRamp[i][0] = red[i];
			s_gammaRamp[i][1] = green[i];
			s_gammaRamp[i][2] = blue[i];
		}
		s_gammaRampModified = qtrue;
	}
}

/*
** WG_ApplyGamma
*/
void WG_ApplyGamma( void )
{
	if ( !s_gammaProgram )
	{
		return;
	}

	qglPushAttrib( GL_ALL_ATTRIB_BITS );

	qglDisable( GL_SCISSOR_TEST );
	qglBindFramebuffer( GL_DRAW_FRAMEBUFFER, s_gammaFramebuffer );
	qglBlitFramebuffer( 0, 0, glConfig.vidWidth, glConfig.vidHeight, 0, 0, glConfig.vidWidth, glConfig.vidHeight, GL_COLOR_BUFFER_BIT, GL_NEAREST );
	qglBindFramebuffer( GL_DRAW_FRAMEBUFFER, 0 );

	qglActiveTextureARB( GL_TEXTURE1_ARB );
	qglBindTexture( GL_TEXTURE_1D, s_gammaRampImage );
	if ( s_gammaRampModified )
	{
		qglTexImage1D( GL_TEXTURE_1D, 0, GL_RGB8, 256, 0, GL_RGB, GL_UNSIGNED_BYTE, s_gammaRamp );
		s_gammaRampModified = qfalse;
	}
	qglActiveTextureARB( GL_TEXTURE0_ARB );
	qglBindTexture( GL_TEXTURE_2D, s_gammaFrameImage );

	qglDisable( GL_DEPTH_TEST );
	qglDisable( GL_STENCIL_TEST );
	qglDisable( GL_ALPHA_TEST );
	qglDisable( GL_BLEND );
	qglDisable( GL_CULL_FACE );
	qglColorMask( GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE );
	qglViewport( 0, 0, glConfig.vidWidth, glConfig.vidHeight );

	qglMatrixMode( GL_PROJECTION );
	qglPushMatrix();
	qglLoadIdentity();
	qglMatrixMode( GL_MODELVIEW );
	qglPushMatrix();
	qglLoadIdentity();

	qglEnable( GL_FRAGMENT_PROGRAM_ARB );
	qglBindProgramARB( GL_FRAGMENT_PROGRAM_ARB, s_gammaProgram );

	qglBegin( GL_QUADS );
	qglTexCoord2f( 0, 0 );
	qglVertex2f( -1, -1 );
	qglTexCoord2f( 1, 0 );
	qglVertex2f( 1, -1 );
	qglTexCoord2f( 1, 1 );
	qglVertex2f( 1, 1 );
	qglTexCoord2f( 0, 1 );
	qglVertex2f( -1, 1 );
	qglEnd();

	qglBindProgramARB( GL_FRAGMENT_PROGRAM_ARB, 0 );

	qglPopMatrix();
	qglMatrixMode( GL_PROJECTION );
	qglPopMatrix();

	qglPopAttrib();
}

void GLimp_BigSuspend( void )
{
}

void GLimp_BigResume( void )
{
}

void GLimp_Suspend( void )
{
}

void GLimp_Resume( void )
{
}

/*
** WG_RestoreGamma
*/
void WG_RestoreGamma( void )
{
	if ( glConfig.deviceSupportsGamma )
	{
		if ( qwglSetDeviceGammaRamp3DFX )
		{
			qwglSetDeviceGammaRamp3DFX( glw_state.hDC, s_oldHardwareGamma );
		}
	}
}
