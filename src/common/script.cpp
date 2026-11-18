//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// C++ implementaion of tokenizing text interpretation.  Class accepts filename
// to load or pointer to preloaded text data.  Standard tokenizing operations
// such as skip white-space, get string, get integer, get float, get token,
// and skip line are implemented.
//

#if defined( GAME_DLL )
#include "g_local.h"
#endif

#include "script.h"

#if defined( CGAME_DLL )
#include "cg_local.h"
#elif !defined( GAME_DLL )
#include "qcommon.h"
#endif

#if !defined( GAME_DLL )
#include <stdlib.h>

#if defined( CGAME_DLL )
//
// cgame dll specific defines
//
#define FILE_FS_FreeFile cgi.FS_FreeFile
#define FILE_FS_ReadFile(a,b) cgi.FS_ReadFile(a,b,qfalse)
#define FILE_Malloc cgi.Malloc
#define FILE_Free cgi.Free

#else

#define FILE_FS_FreeFile FS_FreeFile
#define FILE_FS_ReadFile FS_ReadFile
#define FILE_Malloc Z_Malloc
#define FILE_Free Z_Free

#endif
#endif

#define TOKENCOMMENT      (';')
#if defined( GAME_DLL )
#define TOKENCOMMENT2     ('#')
#endif

#define TOKENEOL          ('\n')
#define TOKENSPACE        (' ')

Script::~Script() {
	Close();
}

Script::Script() {
	buffer = NULL;
	script_p = NULL;
	end_p = NULL;
	line = 0;
#if defined( GAME_DLL )
	releaseBuffer = qfalse;
	tokenready = qfalse;
#else
	releaseBuffer = false;
	tokenready = false;
#endif
	memset( token, 0, sizeof( token ) );
}

void Script::Close( void ) {
	if ( releaseBuffer && buffer ) {
#if defined( GAME_DLL )
		gi.Free( (void *)buffer );
#else
		FILE_Free( (void *)buffer );
#endif
	}

	buffer = NULL;
	script_p = NULL;
	end_p = NULL;
	line = 0;
#if defined( GAME_DLL )
	releaseBuffer = qfalse;
	tokenready = qfalse;
#else
	releaseBuffer = false;
	tokenready = false;
#endif
	memset( token, 0, sizeof( token ) );
}

/*
==============
=
= Reset
=
==============
*/

void Script::Reset( void ) {
	script_p = buffer;
	line = 1;
#if defined( GAME_DLL )
	tokenready = qfalse;
#else
	tokenready = false;
#endif
}

/*
==============
=
= MarkPosition
=
==============
*/

void Script::MarkPosition( scriptmarker_t *mark ) {
	assert( mark );

	mark->tokenready = tokenready;
	mark->offset = script_p - buffer;
	mark->line = line;
	strcpy( mark->token, token );
}

/*
==============
=
= RestorePosition
=
==============
*/

void Script::RestorePosition( scriptmarker_t *mark ) {
	assert( mark );

	tokenready = mark->tokenready;
	if ( ( mark->offset < 0 ) || ( mark->offset > length ) ) {
		script_p = end_p;
	} else {
		script_p = buffer + mark->offset;
	}
	line = mark->line;
	Q_strncpyz( token, mark->token, sizeof( token ) );

	assert( script_p <= end_p );
	if ( script_p > end_p ) {
		script_p = end_p;
	}
}

/*
==============
=
= UnGet
=
= Signals that the current token was not used, and should be reported
= for the next GetToken.  Note that

GetToken (true);
UnGetToken ();
GetToken (false);

= could cross a line boundary.
=
==============
*/

void Script::UnGetToken( void ) {
#if defined( GAME_DLL )
	tokenready = qtrue;
#else
	tokenready = true;
#endif
}

/*
==============
=
= Filename
=
==============
*/

const char *Script::Filename( void ) {
	return filename.c_str();
}

/*
==============
=
= GetLineNumber
=
==============
*/

int Script::GetLineNumber( void ) {
	return line;
}

const char *Script::Token( void ) {
	return token;
}

#if defined( GAME_DLL )

/*
==============
=
= CheckOverflow
=
==============
*/

void Script::CheckOverflow( void ) {
	if ( script_p >= end_p ) {
		gi.Error( ERR_DROP, "End of token file reached prematurely reading %s\n", filename.c_str() );
	}
}

/*
==============
=
= SkipWhiteSpace
=
==============
*/

void Script::SkipWhiteSpace( qboolean crossline ) {
	//
	// skip space
	//
	CheckOverflow();

	while ( *script_p <= TOKENSPACE ) {
		if ( *script_p++ == TOKENEOL ) {
			if ( !crossline ) {
				gi.Error( ERR_DROP, "Line %i is incomplete in file %s\n", line, filename.c_str() );
			}

			line++;
		}
		CheckOverflow();
	}
}

/*
==============
=
= SkipToEOL
=
==============
*/

qboolean Script::SkipToEOL( void ) {
	if ( script_p >= end_p ) {
		return qtrue;
	}

	while ( *script_p != TOKENEOL ) {
		if ( script_p >= end_p ) {
			return qtrue;
		}
		script_p++;
	}
	return qfalse;
}

qboolean Script::AtComment( void ) {
	if ( script_p >= end_p ) {
		return qfalse;
	}

	if ( *script_p == TOKENCOMMENT ) {
		return qtrue;
	}

	if ( *script_p == TOKENCOMMENT2 ) {
		return qtrue;
	}

	// Two or more character comment specifiers
	if ( ( script_p + 1 ) >= end_p ) {
		return qfalse;
	}

	if ( ( *script_p == '/' ) && ( *( script_p + 1 ) == '/' ) ) {
		return qtrue;
	}

	return qfalse;
}

/*
==============
=
= SkipNonToken
=
==============
*/

void Script::SkipNonToken( qboolean crossline ) {
	//
	// skip space and comments
	//
	SkipWhiteSpace( crossline );
	while ( AtComment() ) {
		SkipToEOL();
		SkipWhiteSpace( crossline );
	}
}

/*
=============================================================================
=
= Token section
=
=============================================================================
*/

/*
==============
=
= TokenAvailable
=
==============
*/

qboolean Script::TokenAvailable( qboolean crossline ) {
	if ( script_p >= end_p ) {
		return qfalse;
	}

	while ( 1 ) {
		while ( *script_p <= TOKENSPACE ) {
			if ( *script_p == TOKENEOL ) {
				if ( crossline == false ) {
					return ( qfalse );
				}
				line++;
			}

			script_p++;
			if ( script_p >= end_p ) {
				return qfalse;
			}
		}

		if ( AtComment() ) {
			qboolean done;

			done = SkipToEOL();
			if ( done ) {
				return qfalse;
			}
		} else {
			break;
		}
	}

	return qtrue;
}

/*
==============
=
= CommentAvailable
=
==============
*/

qboolean Script::CommentAvailable( qboolean crossline ) {
	const char *searchptr;

	searchptr = script_p;

	if ( searchptr >= end_p ) {
		return qfalse;
	}

	while ( *searchptr <= TOKENSPACE ) {
		if ( ( *searchptr == TOKENEOL ) && ( !crossline ) ) {
			return qfalse;
		}
		searchptr++;
		if ( searchptr >= end_p ) {
			return qfalse;
		}
	}

	return qtrue;
}

/*
==============
=
= Get
=
==============
*/
qboolean Script::AtString( qboolean crossline ) {
	//
	// skip space
	//
	SkipNonToken( crossline );

	return (qboolean)( *script_p == '"' );
}

/*
==============
=
= Get
=
==============
*/

const char *Script::GetToken( qboolean crossline ) {
	char *token_p;

	// is a token already waiting?
	if ( tokenready ) {
		tokenready = qfalse;
		return token;
	}

	//
	// skip space
	//
	SkipNonToken( crossline );

	//
	// copy token
	//

	if ( *script_p == '"' ) {
		return GetString( crossline );
	}

	token_p = token;
	while ( *script_p > TOKENSPACE && !AtComment() ) {
		if ( ( *script_p == '\\' ) && ( script_p < end_p - 1 ) ) {
			script_p++;
			switch ( *script_p ) {
			case 'n': *token_p++ = '\n'; break;
			case 'r': *token_p++ = '\n'; break;
			case '\'': *token_p++ = '\''; break;
			case '\"': *token_p++ = '\"'; break;
			case '\\': *token_p++ = '\\'; break;
			default: *token_p++ = *script_p; break;
			}
			script_p++;
		} else {
			*token_p++ = *script_p++;
		}

		if ( token_p == &token[MAXTOKEN] ) {
			gi.Error( ERR_DROP, "Token too large on line %i in file %s\n", line, filename.c_str() );
		}

		if ( script_p == end_p ) {
			break;
		}
	}

	*token_p = 0;

	return token;
}

/*
==============
=
= GetLine
=
==============
*/

const char *Script::GetLine( qboolean crossline ) {
	const char *start;
	int         size;

	// is a token already waiting?
	if ( tokenready ) {
		tokenready = qfalse;
		return token;
	}

	//
	// skip space
	//
	SkipNonToken( crossline );

	//
	// copy token
	//
	start = script_p;
	SkipToEOL();
	size = script_p - start;
	if ( size < MAXTOKEN - 1 ) {
		memcpy( token, start, size );
		token[size] = '\0';
	} else {
		gi.Error( ERR_DROP, "Token too large on line %i in file %s\n", line, filename.c_str() );
	}

	return token;
}

/*
==============
=
= GetRaw
=
==============
*/

const char *Script::GetRaw( void ) {
	const char *start;
	int         size;

	//
	// skip white space
	//
	SkipWhiteSpace( qtrue );

	//
	// copy token
	//
	start = script_p;
	SkipToEOL();
	size = script_p - start;
	if ( size < MAXTOKEN - 1 ) {
		memset( token, 0, sizeof( token ) );
		memcpy( token, start, size );
	} else {
		gi.Error( ERR_DROP, "Token too large on line %i in file %s\n", line, filename.c_str() );
	}

	return token;
}

/*
==============
=
= GetString
=
==============
*/

const char *Script::GetString( qboolean crossline ) {
	int   startline;
	char *token_p;

	// is a token already waiting?
	if ( tokenready ) {
		tokenready = qfalse;
		return token;
	}

	//
	// skip space
	//
	SkipNonToken( crossline );

	if ( *script_p != '"' ) {
		gi.Error( ERR_DROP, "Expecting string on line %i in file %s\n", line, filename.c_str() );
	}

	script_p++;

	startline = line;
	token_p = token;
	while ( *script_p != '"' ) {
		if ( *script_p == TOKENEOL ) {
			gi.Error( ERR_DROP, "Line %i is incomplete while reading string in file %s\n", line, filename.c_str() );
		}

		if ( ( *script_p == '\\' ) && ( script_p < end_p - 1 ) ) {
			script_p++;
			switch ( *script_p ) {
			case 'n': *token_p++ = '\n'; break;
			case 'r': *token_p++ = '\n'; break;
			case '\'': *token_p++ = '\''; break;
			case '\"': *token_p++ = '\"'; break;
			case '\\': *token_p++ = '\\'; break;
			default: *token_p++ = *script_p; break;
			}
			script_p++;
		} else {
			*token_p++ = *script_p++;
		}

		if ( script_p >= end_p ) {
			gi.Error( ERR_DROP, "End of token file reached prematurely while reading string on\n"
				"line %d in file %s\n", startline, filename.c_str() );
		}

		if ( token_p == &token[MAXTOKEN] ) {
			gi.Error( ERR_DROP, "String too large on line %i in file %s\n", line, filename.c_str() );
		}
	}

	*token_p = 0;

	// skip last quote
	script_p++;

	return token;
}

/*
==============
=
= GetSpecific
=
==============
*/

qboolean Script::GetSpecific( const char *string ) {
	do {
		if ( !TokenAvailable( qtrue ) ) {
			return qfalse;
		}
		GetToken( qtrue );
	} while ( strcmp( token, string ) );

	return qtrue;
}

/*
==============
=
= GetInteger
=
==============
*/

int Script::GetInteger( qboolean crossline ) {
	GetToken( crossline );
	return atoi( token );
}

/*
==============
=
= GetDouble
=
==============
*/

double Script::GetDouble( qboolean crossline ) {
	GetToken( crossline );
	return atof( token );
}

/*
==============
=
= GetFloat
=
==============
*/

float Script::GetFloat( qboolean crossline ) {
	return (float)GetDouble( crossline );
}

/*
==============
=
= GetVector
=
==============
*/

Vector Script::GetVector( qboolean crossline ) {
	return Vector( GetFloat( crossline ), GetFloat( crossline ), GetFloat( crossline ) );
}

/*
===================
=
= LinesInFile
=
===================
*/
int Script::LinesInFile( void ) {
	qboolean    temp_tokenready;
	const char *temp_script_p;
	int         temp_line;
	char        temp_token[MAXTOKEN];
	int         numentries;

	temp_tokenready = tokenready;
	temp_script_p = script_p;
	temp_line = line;
	strcpy( temp_token, token );

	numentries = 0;

	Reset();
	while ( TokenAvailable( qtrue ) ) {
		GetLine( qtrue );
		numentries++;
	}

	tokenready = temp_tokenready;
	script_p = temp_script_p;
	line = temp_line;
	strcpy( token, temp_token );

	return numentries;
}

/*
==============
=
= Parse
=
==============
*/

void Script::Parse( const char *data, int length, const char *name ) {
	Close();

	buffer = data;
	Reset();
	end_p = script_p + length;
	this->length = length;
	filename = name;
}

/*
==============
=
= Load
=
==============
*/

void Script::LoadFile( const char *name ) {
	int         length;
	byte       *buffer;
	byte       *tempbuf;
	const char *const_buffer;

	Close();

	length = gi.FS_ReadFile( name, (void **)&tempbuf, qtrue );
	if ( length < 0 ) {
		error( "LoadFile", "Couldn't load %s\n", name );
	}
	// create our own space
	buffer = (byte *)gi.Malloc( length );
	// copy the file over to our space
	memcpy( buffer, tempbuf, length );
	// free the file
	gi.FS_FreeFile( tempbuf );

	const_buffer = (char *)buffer;

	Parse( const_buffer, length, name );
	releaseBuffer = qtrue;
}

#else

/*
==============
=
= SkipToEOL
=
==============
*/

bool Script::SkipToEOL( void ) {
	if ( script_p >= end_p ) {
		return true;
	}

	while ( *script_p != TOKENEOL ) {
		if ( script_p >= end_p ) {
			return true;
		}
		script_p++;
	}
	return false;
}

/*
==============
=
= CheckOverflow
=
==============
*/

void Script::CheckOverflow( void ) {
	if ( script_p >= end_p ) {
		Com_Error( ERR_DROP, "End of token file reached prematurely reading %s\n", filename.c_str() );
	}
}

/*
==============
=
= SkipWhiteSpace
=
==============
*/

void Script::SkipWhiteSpace( bool crossline ) {
	//
	// skip space
	//
	CheckOverflow();

	while ( ( *script_p <= TOKENSPACE ) || ( *script_p == ',' ) ) {
		if ( *script_p++ == TOKENEOL ) {
			if ( !crossline ) {
				Com_Error( ERR_DROP, "Line %i is incomplete in file %s\n", line, filename.c_str() );
			}

			line++;
		}
		CheckOverflow();
	}
}

bool Script::AtComment( void ) {
	if ( script_p >= end_p ) {
		return false;
	}

	if ( *script_p == TOKENCOMMENT ) {
		return true;
	}

	// Two or more character comment specifiers
	if ( ( script_p + 1 ) >= end_p ) {
		return false;
	}

	if ( ( *script_p == '/' ) && ( *( script_p + 1 ) == '/' ) ) {
		return true;
	}

	return false;
}

/*
==============
=
= SkipNonToken
=
==============
*/

void Script::SkipNonToken( bool crossline ) {
	//
	// skip space and comments
	//
	SkipWhiteSpace( crossline );
	while ( AtComment() ) {
		SkipToEOL();
		SkipWhiteSpace( crossline );
	}
}

/*
=============================================================================
=
= Token section
=
=============================================================================
*/

/*
==============
=
= TokenAvailable
=
==============
*/

bool Script::TokenAvailable( bool crossline ) {
	if ( script_p >= end_p ) {
		return false;
	}

	while ( 1 ) {
		while ( *script_p <= TOKENSPACE ) {
			if ( *script_p == TOKENEOL ) {
				if ( crossline == false ) {
					return ( false );
				}
				line++;
			}

			script_p++;
			if ( script_p >= end_p ) {
				return false;
			}
		}

		if ( AtComment() ) {
			bool done;

			done = SkipToEOL();
			if ( done ) {
				return false;
			}
		} else {
			break;
		}
	}

	return true;
}

/*
==============
=
= CommentAvailable
=
==============
*/

bool Script::CommentAvailable( bool crossline ) {
	const char *searchptr;

	searchptr = script_p;

	if ( searchptr >= end_p ) {
		return false;
	}

	while ( *searchptr <= TOKENSPACE ) {
		if ( ( *searchptr == TOKENEOL ) && ( !crossline ) ) {
			return false;
		}
		searchptr++;
		if ( searchptr >= end_p ) {
			return false;
		}
	}

	return true;
}

/*
==============
=
= Get
=
==============
*/
bool Script::AtString( bool crossline ) {
	//
	// skip space
	//
	SkipNonToken( crossline );

	return ( *script_p == '"' );
}

/*
==============
=
= Get
=
==============
*/

const char *Script::GetToken( bool crossline ) {
	char *token_p;

	// is a token already waiting?
	if ( tokenready ) {
		tokenready = false;
		return token;
	}

	//
	// skip space
	//
	SkipNonToken( crossline );

	//
	// copy token
	//

	if ( *script_p == '"' ) {
		return GetString( crossline );
	}

	token_p = token;
	while ( *script_p > TOKENSPACE && *script_p != ',' && !AtComment() ) {
		if ( ( *script_p == '\\' ) && ( script_p < end_p - 1 ) ) {
			script_p++;
			switch ( *script_p ) {
			case 'n': *token_p++ = '\n'; break;
			case 'r': *token_p++ = '\n'; break;
			case '\'': *token_p++ = '\''; break;
			case '\"': *token_p++ = '\"'; break;
			case '\\': *token_p++ = '\\'; break;
			default: *token_p++ = *script_p; break;
			}
			script_p++;
		} else {
			*token_p++ = *script_p++;
		}

		if ( token_p == &token[MAXTOKEN] ) {
			Com_Error( ERR_DROP, "Token too large on line %i in file %s\n", line, filename.c_str() );
		}

		if ( script_p == end_p ) {
			break;
		}
	}

	*token_p = 0;

	return token;
}

/*
==============
=
= GetLine
=
==============
*/

const char *Script::GetLine( bool crossline ) {
	const char *start;
	int         size;

	// is a token already waiting?
	if ( tokenready ) {
		tokenready = false;
		return token;
	}

	//
	// skip space
	//
	SkipNonToken( crossline );

	//
	// copy token
	//
	start = script_p;
	SkipToEOL();
	size = script_p - start;
	if ( size < MAXTOKEN - 1 ) {
		memcpy( token, start, size );
		token[size] = '\0';
	} else {
		Com_Error( ERR_DROP, "Token too large on line %i in file %s\n", line, filename.c_str() );
	}

	return token;
}

/*
==============
=
= GetRaw
=
==============
*/

const char *Script::GetRaw( void ) {
	const char *start;
	int         size;

	//
	// skip white space
	//
	SkipWhiteSpace( true );

	//
	// copy token
	//
	start = script_p;
	SkipToEOL();
	size = script_p - start;
	if ( size < MAXTOKEN - 1 ) {
		memset( token, 0, sizeof( token ) );
		memcpy( token, start, size );
	} else {
		Com_Error( ERR_DROP, "Token too large on line %i in file %s\n", line, filename.c_str() );
	}

	return token;
}

/*
==============
=
= GetString
=
==============
*/

const char *Script::GetString( bool crossline ) {
	int   startline;
	char *token_p;

	// is a token already waiting?
	if ( tokenready ) {
		tokenready = false;
		return token;
	}

	//
	// skip space
	//
	SkipNonToken( crossline );

	if ( *script_p != '"' ) {
		Com_Error( ERR_DROP, "Expecting string on line %i in file %s\n", line, filename.c_str() );
	}

	script_p++;

	startline = line;
	token_p = token;
	while ( *script_p != '"' ) {
		if ( *script_p == TOKENEOL ) {
			Com_Error( ERR_DROP, "Line %i is incomplete while reading string in file %s\n", line, filename.c_str() );
		}

		if ( ( *script_p == '\\' ) && ( script_p < end_p - 1 ) ) {
			script_p++;
			switch ( *script_p ) {
			case 'n': *token_p++ = '\n'; break;
			case 'r': *token_p++ = '\n'; break;
			case '\'': *token_p++ = '\''; break;
			case '\"': *token_p++ = '\"'; break;
			case '\\': *token_p++ = '\\'; break;
			default: *token_p++ = *script_p; break;
			}
			script_p++;
		} else {
			*token_p++ = *script_p++;
		}

		if ( script_p >= end_p ) {
			Com_Error( ERR_DROP, "End of token file reached prematurely while reading string on\n"
				"line %d in file %s\n", startline, filename.c_str() );
		}

		if ( token_p == &token[MAXTOKEN] ) {
			Com_Error( ERR_DROP, "String too large on line %i in file %s\n", line, filename.c_str() );
		}
	}

	*token_p = 0;

	// skip last quote
	script_p++;

	return token;
}

const char *Script::GetExpression( bool crossline ) {
	char *token_p;

	// is a token already waiting?
	if ( tokenready ) {
		tokenready = false;
		return token;
	}

	//
	// skip space
	//
	SkipNonToken( crossline );

	//
	// copy token
	//

	if ( *script_p == '"' ) {
		return GetString( crossline );
	}

	token_p = token;
	while ( *script_p != ',' && !AtComment() ) {
		if ( ( *script_p == '\\' ) && ( script_p < end_p - 1 ) ) {
			script_p++;
			switch ( *script_p ) {
			case 'n': *token_p++ = '\n'; break;
			case 'r': *token_p++ = '\n'; break;
			case '\'': *token_p++ = '\''; break;
			case '\"': *token_p++ = '\"'; break;
			case '\\': *token_p++ = '\\'; break;
			default: *token_p++ = *script_p; break;
			}
			script_p++;
		} else {
			*token_p++ = *script_p++;
		}

		if ( token_p == &token[MAXTOKEN] ) {
			Com_Error( ERR_DROP, "Token too large on line %i in file %s\n", line, filename.c_str() );
		}

		if ( script_p == end_p ) {
			break;
		}
	}

	*token_p = 0;

	return token;
}

/*
==============
=
= GetSpecific
=
==============
*/

bool Script::GetSpecific( const char *string ) {
	do {
		if ( !TokenAvailable( true ) ) {
			return false;
		}
		GetToken( true );
	} while ( strcmp( token, string ) );

	return true;
}

/*
==============
=
= GetInteger
=
==============
*/

int Script::GetInteger( bool crossline ) {
	GetToken( crossline );
	return atoi( token );
}

/*
==============
=
= GetDouble
=
==============
*/

double Script::GetDouble( bool crossline ) {
	GetToken( crossline );
	return atof( token );
}

/*
==============
=
= GetFloat
=
==============
*/

float Script::GetFloat( bool crossline ) {
	return (float)GetDouble( crossline );
}

/*
==============
=
= GetVector
=
==============
*/

Vector Script::GetVector( bool crossline ) {
	return Vector( GetFloat( crossline ), GetFloat( crossline ), GetFloat( crossline ) );
}

/*
===================
=
= LinesInFile
=
===================
*/
int Script::LinesInFile( void ) {
	bool        temp_tokenready;
	const char *temp_script_p;
	int         temp_line;
	char        temp_token[MAXTOKEN];
	int         numentries;

	temp_tokenready = tokenready;
	temp_script_p = script_p;
	temp_line = line;
	strcpy( temp_token, token );

	numentries = 0;

	Reset();
	while ( TokenAvailable( true ) ) {
		GetLine( true );
		numentries++;
	}

	tokenready = temp_tokenready;
	script_p = temp_script_p;
	line = temp_line;
	strcpy( token, temp_token );

	return numentries;
}

/*
==============
=
= Parse
=
==============
*/

void Script::Parse( const char *data, int length, const char *name ) {
	Close();

	buffer = data;
	Reset();
	end_p = script_p + length;
	this->length = length;
	filename = name;
}

/*
==============
=
= Load
=
==============
*/

void Script::LoadFile( const char *name ) {
	int   length;
	char *buf;

	Close();

	length = FILE_FS_ReadFile( name, (void **)&buf );

	if ( length == -1 ) {
		error( "LoadFile", "Couldn't load %s\n", name );
	}

	buffer = (char *)FILE_Malloc( length );
	memcpy( (void *)buffer, buf, length );
	FILE_FS_FreeFile( buf );

	Parse( buffer, length, name );
	releaseBuffer = true;
}

#endif

CLASS_DECLARATION( Class, Script, NULL ) {
	{ NULL, NULL }
};
