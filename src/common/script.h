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

#ifndef __SCRIPT_H__
#define __SCRIPT_H__

#include "class.h"
#include "vector.h"
#include "str.h"

#if defined( GAME_DLL )
#include "archive.h"
#endif

#define	MAXTOKEN	256

typedef struct
{
#if defined( GAME_DLL )
	qboolean tokenready;
#else
	bool tokenready;
#endif
	int  offset;
	int  line;
	char token[MAXTOKEN];
} scriptmarker_t;

class Script : public Class {
protected:
#if defined( GAME_DLL )
	qboolean tokenready;
#else
	bool tokenready;
#endif

	str         filename;
	const char *script_p;
	const char *end_p;

	int  line;
	char token[MAXTOKEN];

#if defined( GAME_DLL )
	qboolean releaseBuffer;
#else
	bool releaseBuffer;
#endif

#if defined( GAME_DLL )
	qboolean AtComment( void );
#else
	bool AtComment( void );
#endif
	void CheckOverflow( void );

public:
	~Script();
	Script();
	void        Close( void );
	const char *buffer;
	int         length;

	CLASS_PROTOTYPE( Script );

	void        Reset( void );
	const char *Filename( void );
	int         GetLineNumber( void );
	const char *Token( void );
	void        MarkPosition( scriptmarker_t *mark );
	void        RestorePosition( scriptmarker_t *mark );
	void        UnGetToken( void );
	const char *GetRaw( void );
	int         LinesInFile( void );
	void        Parse( const char *data, int length, const char *name );
	void        LoadFile( const char *name );

#if defined( GAME_DLL )
	qboolean     SkipToEOL( void );
	void         SkipWhiteSpace( qboolean crossline );
	void         SkipNonToken( qboolean crossline );
	qboolean     TokenAvailable( qboolean crossline );
	qboolean     CommentAvailable( qboolean crossline );
	qboolean     AtString( qboolean crossline );
	const char  *GetToken( qboolean crossline );
	const char  *GetLine( qboolean crossline );
	const char  *GetString( qboolean crossline );
	qboolean     GetSpecific( const char *string );
	int          GetInteger( qboolean crossline );
	double       GetDouble( qboolean crossline );
	float        GetFloat( qboolean crossline );
	Vector       GetVector( qboolean crossline );
	virtual void Archive( Archiver &arc );
#else
	bool SkipToEOL( void );
	void SkipWhiteSpace( bool crossline );

	void        SkipNonToken( bool crossline );
	bool        TokenAvailable( bool crossline );
	bool        CommentAvailable( bool crossline );
	bool        AtString( bool crossline );
	const char *GetToken( bool crossline );
	const char *GetLine( bool crossline );
	const char *GetString( bool crossline );
	const char *GetExpression( bool crossline );
	bool        GetSpecific( const char *string );
	int         GetInteger( bool crossline );
	double      GetDouble( bool crossline );
	float       GetFloat( bool crossline );
	Vector      GetVector( bool crossline );
#endif
};

#if defined( GAME_DLL )

inline void Script::Archive( Archiver &arc ) {
	int pos;

	Class::Archive( arc );

	arc.ArchiveString( &filename );
	if ( arc.Loading() ) {
		//
		// load the file in
		//
		LoadFile( filename.c_str() );
	}
	arc.ArchiveBoolean( &tokenready );

	if ( arc.Saving() ) {
		//
		// save out current pointer as an offset
		//
		pos = script_p - buffer;
	}
	arc.ArchiveInteger( &pos );
	if ( arc.Loading() ) {
		//
		// restore the script pointer
		//
		script_p = buffer + pos;
	}
	arc.ArchiveInteger( &line );
	arc.ArchiveRaw( token, sizeof( token ) );
}

#endif

#endif
