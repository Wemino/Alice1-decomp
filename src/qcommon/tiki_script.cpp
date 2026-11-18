#include "q_shared.h"
#include "tiki_script.h"

#include "qcommon.h"

#define TOKENCOMMENT      (';')
#define TOKENCOMMENT2     ('#')
#define TOKENEOL          ('\n')
#define TOKENSPACE        (' ')

TikiScript::~TikiScript() {
	Close();
}

TikiScript::TikiScript() {
	error = 0;
	buffer = NULL;
	script_p = NULL;
	end_p = NULL;
	line = 0;
	releaseBuffer = qfalse;
	tokenready = qfalse;
	memset( token, 0, sizeof( token ) );
	include = NULL;
	parent = NULL;
	nummacros = 0;
}

const char *TikiScript::Filename( void ) {
	return filename;
}

int TikiScript::GetLineNumber( void ) {
	return line;
}

qboolean TikiScript::SkipToEOL( void ) {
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

void TikiScript::CheckOverflow( void ) {
	if ( script_p >= end_p ) {
		error = 1;
		Com_DPrintf( "End of token file reached prematurely reading %s\n", filename );
	}
}

void TikiScript::SkipWhiteSpace( qboolean crossline ) {
	//
	// skip space
	//
	CheckOverflow();
	if ( error ) {
		return;
	}

	while ( *script_p <= TOKENSPACE ) {
		if ( *script_p++ == TOKENEOL ) {
			if ( !crossline ) {
				Com_DPrintf( "Line %i is incomplete in file %s\n", line, filename );
				return;
			}

			line++;
		}
		CheckOverflow();
		if ( error ) {
			return;
		}
	}
}

qboolean TikiScript::AtComment( void ) {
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

	if ( ( *script_p == '/' ) && ( *( script_p + 1 ) == '*' ) ) {
		return qtrue;
	}

	return qfalse;
}

qboolean TikiScript::AtExtendedComment( void ) {
	if ( script_p >= end_p ) {
		return qfalse;
	}

	if ( ( script_p + 1 ) >= end_p ) {
		return qfalse;
	}

	if ( ( *script_p == '/' ) && ( *( script_p + 1 ) == '*' ) ) {
		return qtrue;
	}

	return qfalse;
}

void TikiScript::SkipExtendedComment( void ) {
	CheckOverflow();

	if ( error ) {
		return;
	}

	while ( ( script_p < end_p ) && ( ( script_p + 1 ) < end_p ) ) {
		if ( ( *script_p == '*' ) && ( *( script_p + 1 ) == '\\' ) ) {
			break;
		}
		script_p++;
	}
}

qboolean TikiScript::AtCommand( void ) {
	if ( ( script_p < end_p ) && ( *script_p == '$' ) && ( ( script_p + 1 ) < end_p ) ) {
		return (qboolean)( *( script_p + 1 ) != '$' );
	}

	return qfalse;
}

void TikiScript::AddMacro( const char *name, const char *macro ) {
	TikiScript *t;
	int         i;

	t = this;
	do {
		for ( i = 0; i < t->nummacros; i++ ) {
			if ( !Q_stricmp( name, t->macros[i].name ) ) {
				return;
			}
		}

		if ( t->nummacros < MAXMACROS ) {
			strcpy( t->macros[t->nummacros].name, name );
			strcpy( t->macros[t->nummacros].macro, macro );
			t->nummacros++;
		} else {
			Com_DPrintf( "Too many %cdefine in file %s\n", '$', t->filename );
		}

		t = t->parent;
	} while ( t );
}

qboolean TikiScript::Completed( void ) {
	return (qboolean)( script_p >= end_p );
}

const char *TikiScript::FindMacro( const char *name ) {
	int i;

	for ( i = 0; i < nummacros; i++ ) {
		if ( !Q_stricmp( name, macros[i].name ) ) {
			return macros[i].macro;
		}
	}

	return NULL;
}

qboolean TikiScript::CommentAvailable( qboolean crossline ) {
	const char *search_p;

	search_p = script_p;
	if ( search_p >= end_p ) {
		return qfalse;
	}

	while ( *search_p <= TOKENSPACE ) {
		if ( *search_p == TOKENEOL && !crossline ) {
			return qfalse;
		}

		search_p++;
		if ( search_p >= end_p ) {
			return qfalse;
		}
	}

	return qtrue;
}

void TikiScript::UnGetToken( void ) {
	TikiScript *t;

	t = this;
	while ( t->include ) {
		t = t->include;
	}

	t->tokenready = qtrue;
}

const char *TikiScript::Token( void ) {
	if ( include ) {
		return include->token;
	}

	return token;
}

void TikiScript::Uninclude( void ) {
	if ( include ) {
		include->Close();
		delete include;
		include = NULL;
	}
}

qboolean TikiScript::TokenAvailable( qboolean crossline ) {
	qboolean available;

	if ( include ) {
		available = include->TokenAvailable( crossline );
		if ( available || !crossline || !include->Completed() ) {
			return available;
		}
		Uninclude();
	}

	if ( tokenready ) {
		return qtrue;
	}

	if ( script_p >= end_p ) {
		return qfalse;
	}

	while ( 1 ) {
		while ( *script_p <= TOKENSPACE ) {
			if ( *script_p == TOKENEOL ) {
				if ( !crossline ) {
					return qfalse;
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

			if ( AtExtendedComment() ) {
				SkipExtendedComment();
			}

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

const char *TikiScript::GetRaw( void ) {
	const char *start;
	int         size;

	if ( include ) {
		start = include->GetRaw();
		if ( *start || !include->Completed() ) {
			return start;
		}
		Uninclude();
	}

	//
	// skip white space
	//
	SkipWhiteSpace( qtrue );

	if ( error ) {
		return "";
	}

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
		Com_DPrintf( "Token too large on line %i in file %s\n", line, filename );
	}

	return token;
}

void TikiScript::Close( void ) {
	Uninclude();

	if ( releaseBuffer && buffer ) {
		Z_Free( (void *)buffer );
	}

	buffer = NULL;
	script_p = NULL;
	end_p = NULL;
	line = 0;
	error = 0;
	releaseBuffer = qfalse;
	tokenready = qfalse;
	nummacros = 0;
	memset( token, 0, sizeof( token ) );
}

void TikiScript::Reset( void ) {
	Uninclude();
	nummacros = 0;
	error = 0;
	script_p = buffer;
	line = 1;
	tokenready = qfalse;
}

void TikiScript::Parse( const char *data, int length, const char *name ) {
	Close();

	buffer = data;
	Reset();
	end_p = script_p + length;
	this->length = length;
	strncpy( filename, name, sizeof( filename ) );
}

qboolean TikiScript::LoadFile( const char *name, qboolean quiet ) {
	int   length;
	byte *tempbuf;

	Close();

	length = FS_ReadFileEx( name, (void **)&tempbuf, quiet );
	if ( length < 0 ) {
		if ( !quiet ) {
			Com_DPrintf( "Tiki:LoadFile Couldn't load %s\n", name );
		}
		return qfalse;
	}
	// create our own space
	buffer = (char *)Z_Malloc( length + 1 );
	// copy the file over to our space
	memcpy( (void *)buffer, tempbuf, length );
	// free the file
	FS_FreeFile( tempbuf );

	Parse( buffer, length, name );
	releaseBuffer = qtrue;

	return (qboolean)!error;
}

qboolean TikiScript::ProcessCommand( qboolean crossline ) {
	int  marker;
	char command[MAXTOKEN];
	char arg1[MAXTOKEN];
	char arg2[MAXTOKEN];
	int  i;

	sscanf( script_p, "%c%255s %255s %255s\n", &marker, command, arg1, arg2 );
	if ( !Q_stricmp( command, "define" ) ) {
		AddMacro( arg1, arg2 );
		SkipToEOL();
		SkipWhiteSpace( crossline );
		return qtrue;
	}

	if ( !Q_stricmp( command, "include" ) ) {
		SkipToEOL();
		SkipWhiteSpace( crossline );
		include = new TikiScript;
		include->LoadFile( arg1, qfalse );
		include->SkipNonToken( crossline );
		for ( i = 0; i < nummacros; i++ ) {
			include->AddMacro( macros[i].name, macros[i].macro );
		}
		include->parent = this;
		return qtrue;
	}

	return qfalse;
}

void TikiScript::SkipNonToken( qboolean crossline ) {
	//
	// skip space and comments
	//
	SkipWhiteSpace( crossline );
	if ( error ) {
		return;
	}

	while ( AtComment() ) {
		if ( AtExtendedComment() ) {
			SkipExtendedComment();
		} else {
			SkipToEOL();
			SkipWhiteSpace( crossline );
		}

		if ( error ) {
			return;
		}
	}

	while ( AtCommand() ) {
		if ( !ProcessCommand( crossline ) || include || error ) {
			break;
		}
	}
}

qboolean TikiScript::AtString( qboolean crossline ) {
	//
	// skip space
	//
	SkipNonToken( crossline );

	if ( include ) {
		return include->AtString( crossline );
	}

	if ( error ) {
		return qfalse;
	}

	return (qboolean)( *script_p == '"' );
}

const char *TikiScript::GetLine( qboolean crossline ) {
	const char *start;
	int         size;

	if ( include ) {
		start = include->GetLine( crossline );
		if ( *start || !crossline || !include->Completed() ) {
			return start;
		}
		Uninclude();
	}

	// is a token already waiting?
	if ( tokenready ) {
		tokenready = qfalse;
		return token;
	}

	//
	// skip space
	//
	SkipNonToken( crossline );

	if ( include ) {
		return include->GetLine( crossline );
	}

	if ( error ) {
		return "";
	}

	//
	// copy token
	//
	start = script_p;
	SkipToEOL();
	size = script_p - start;
	if ( size < MAXTOKEN - 1 ) {
		memcpy( token, start, size );
		token[size] = 0;
	} else {
		Com_DPrintf( "Token too large on line %i in file %s\n", line, filename );
	}

	return token;
}

const char *TikiScript::GetString( qboolean crossline ) {
	int         startline;
	char       *token_p;
	const char *s;

	if ( include ) {
		s = include->GetString( crossline );
		if ( *s || !crossline || !include->Completed() ) {
			return s;
		}
		Uninclude();
	}

	// is a token already waiting?
	if ( tokenready ) {
		tokenready = qfalse;
		return token;
	}

	//
	// skip space
	//
	SkipNonToken( crossline );

	if ( include ) {
		return include->GetString( crossline );
	}

	if ( error ) {
		return "";
	}

	if ( *script_p != '"' ) {
		Com_DPrintf( "Expecting string on line %i in file %s\n", line, filename );
		return token;
	}

	script_p++;

	startline = line;
	token_p = token;
	while ( *script_p != '"' ) {
		if ( *script_p == TOKENEOL ) {
			Com_DPrintf( "Line %i is incomplete while reading string in file %s\n", line, filename );
			return token;
		}

		if ( ( *script_p == '\\' ) && ( script_p < ( end_p - 1 ) ) ) {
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
			Com_DPrintf( "End of token file reached prematurely while reading string on\n"
						 "line %d in file %s\n",
				startline, filename );
			return token;
		}

		if ( token_p == &token[MAXTOKEN] ) {
			Com_DPrintf( "String too large on line %i in file %s\n", line, filename );
			return token;
		}
	}

	*token_p = 0;

	// skip last quote
	script_p++;

	return token;
}

int TikiScript::LinesInFile( void ) {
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

const char *TikiScript::GetToken( qboolean crossline ) {
	const char *s;
	char       *token_p;
	char       *start;
	char       *end;

	if ( include ) {
		s = include->GetToken( crossline );
		if ( *s || !crossline || !include->Completed() ) {
			return s;
		}
		Uninclude();
	}

	// is a token already waiting?
	if ( tokenready ) {
		tokenready = qfalse;
		return token;
	}

	//
	// skip space
	//
	SkipNonToken( crossline );

	if ( include ) {
		return include->GetToken( crossline );
	}

	if ( error ) {
		return "";
	}

	//
	// copy token
	//
	if ( *script_p == '"' ) {
		return GetString( crossline );
	}

	start = NULL;
	end = NULL;
	token_p = token;
	while ( ( *script_p > TOKENSPACE ) && !AtComment() ) {
		if ( ( *script_p == '\\' ) && ( script_p < ( end_p - 1 ) ) ) {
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
			if ( *script_p == '$' ) {
				if ( !start ) {
					start = token_p;
				} else {
					end = token_p;
				}
			}
			*token_p++ = *script_p++;
		}

		if ( token_p == &token[MAXTOKEN] ) {
			Com_DPrintf( "Token too large on line %i in file %s\n", line, filename );
			break;
		}

		if ( script_p == end_p ) {
			break;
		}
	}

	*token_p = 0;

	if ( start ) {
		char        temp[MAXTOKEN];
		char        name[MAXTOKEN];
		const char *macro;
		int         size;

		if ( !end ) {
			end = token_p;
		}
		end--;
		start++;
		size = end - start + 1;
		if ( !size ) {
			size = start - token - 1;
			if ( size ) {
				memcpy( temp, token, size );
			}
			temp[size] = '$';
			temp[size + 1] = 0;
			end += 2;
			if ( *end ) {
				strcat( temp, end );
			}
			strcpy( token, temp );
		} else {
			memcpy( name, start, size );
			name[size] = 0;
			macro = FindMacro( name );
			if ( macro ) {
				size = start - token - 1;
				if ( size ) {
					memcpy( temp, token, size );
				}
				temp[size] = 0;
				strcat( temp, macro );
				end += 2;
				if ( *end ) {
					strcat( temp, end );
				}
				strcpy( token, temp );
			}
		}
	}

	return token;
}

qboolean TikiScript::GetSpecific( const char *string ) {
	qboolean found;

	if ( include ) {
		found = include->GetSpecific( string );
		if ( found || !include->Completed() ) {
			return found;
		}
		Uninclude();
	}

	do {
		if ( !TokenAvailable( qtrue ) ) {
			return qfalse;
		}
		GetToken( qtrue );
	} while ( strcmp( token, string ) );

	return qtrue;
}

int TikiScript::GetInteger( qboolean crossline ) {
	return atoi( GetToken( crossline ) );
}

double TikiScript::GetDouble( qboolean crossline ) {
	return atof( GetToken( crossline ) );
}

float TikiScript::GetFloat( qboolean crossline ) {
	return (float)GetDouble( crossline );
}

void TikiScript::GetVector( qboolean crossline, vec3_t vec ) {
	vec[0] = GetFloat( crossline );
	vec[1] = GetFloat( crossline );
	vec[2] = GetFloat( crossline );
}
