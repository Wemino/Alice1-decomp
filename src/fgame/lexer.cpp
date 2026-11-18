#include "g_local.h"
#include "lexer.h"
#include "worldspawn.h"

char *pr_punctuation[] = {
	"+=", "-=", "*=", "/=", "&=",
	"|=", "++", "--", "&&", "||",
	"<=", ">=", "==", "!=", ";",
	",", "!", "*", "/", "(",
	")", "-", "+", "=", "[",
	"]", "{", "}", "...", ".",
	"<", ">", "#", "&", "|",
	NULL
};

int type_size[8] = { 1, 1, 1, 3, 1, 1, 0, 0 };

type_t type_void( ev_void, &def_void );
type_t type_string( ev_string, &def_string );
type_t type_float( ev_float, &def_float );
type_t type_vector( ev_vector, &def_vector );
type_t type_entity( ev_entity, &def_entity );
type_t type_function( ev_function, &def_function, NULL, &type_void );

def_t def_void( &type_void, str( "temp" ) );
def_t def_string( &type_string, str( "temp" ) );
def_t def_float( &type_float, str( "temp" ) );
def_t def_vector( &type_vector, str( "temp" ) );
def_t def_entity( &type_entity, str( "temp" ) );
def_t def_function( &type_function, str( "temp" ) );

Lexer::Lexer( Program &prg ) {
	program = &prg;
}

void Lexer::NewLine( void ) {
	bool skipped;

	if ( *pos == '\n' ) {
		pos++;
		skipped = true;
	} else {
		skipped = false;
	}

	line++;
	linestart = pos;

	if ( skipped ) {
		pos--;
	}
}

float Lexer::LexNumber( void ) {
	int c;
	int len;

	len = 0;
	c = *pos;
	do {
		token[len] = c;
		len++;
		if ( len >= (int)sizeof( token ) - 1 ) {
			token[0] = 0;
			ParseError( "Token too large" );
		}
		pos++;
		c = *pos;
	} while ( ( c >= '0' && c <= '9' ) || c == '.' );
	token[len] = 0;
	return atof( token );
}

void Lexer::LexName( void ) {
	int c;
	int len;

	len = 0;
	c = *pos;
	do {
		token[len] = c;
		len++;
		if ( len >= (int)sizeof( token ) - 1 ) {
			token[0] = 0;
			ParseError( "Token too large" );
		}
		pos++;
		c = *pos;
	} while ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || c == '_' || ( c >= '0' && c <= '9' ) );
	token[len] = 0;
	token_type = tt_name;
}

void Lexer::LexWhitespace( void ) {
	int c;

	while ( 1 ) {
		// skip whitespace
		while ( ( c = *pos ) <= ' ' ) {
			if ( c == '\n' ) {
				NewLine();
			} else if ( c == 0 ) {
				return;
			}
			pos++;
		}

		// skip double slash comments
		if ( ( c == '/' ) && ( pos[1] == '/' ) ) {
			while ( *pos && ( *pos != '\n' ) ) {
				pos++;
			}
			NewLine();
			pos++;
			continue;
		}

		// skip /* */ comments
		if ( ( c == '/' ) && ( pos[1] == '*' ) ) {
			do {
				pos++;
				if ( pos[0] == '\n' ) {
					NewLine();
				}
				if ( pos[1] == 0 ) {
					return;
				}
			} while ( ( pos[-1] != '*' ) || ( pos[0] != '/' ) );
			pos++;
			continue;
		}

		break;
	}
}

void Lexer::LexPreprocessor( void ) {
	int c;
	int len;

	len = 0;
	c = *pos;
	do {
		token[len] = c;
		len++;
		if ( len >= (int)sizeof( token ) - 1 ) {
			token[0] = 0;
			ParseError( "Token too large" );
		}
		pos++;
		c = *pos;
	} while ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || c == '_' || ( c >= '0' && c <= '9' ) );
	token[len] = 0;
	token_type = tt_preprocessor;
}

void Lexer::ParseError( const char *error, ... ) {
	va_list argptr;
	char    string[1024];

	va_start( argptr, error );
	_vsnprintf( string, sizeof( string ) - 1, error, argptr );
	va_end( argptr );
	string[sizeof( string ) - 1] = 0;

	gi.Printf( "%s(%i) : %s\n", program->s_file.c_str(), line, string );

	throw "Error";
}

type_t *Lexer::CheckType( void ) {
	type_t *type;

	if ( !strcmp( token, "float" ) )
		type = &type_float;
	else if ( !strcmp( token, "vector" ) )
		type = &type_vector;
	else if ( !strcmp( token, "float" ) )
		type = &type_float;
	else if ( !strcmp( token, "entity" ) )
		type = &type_entity;
	else if ( !strcmp( token, "string" ) )
		type = &type_string;
	else if ( !strcmp( token, "void" ) )
		type = &type_void;
	else
		type = NULL;

	return type;
}

void Lexer::LexString( void ) {
	int c;
	int len;

	len = 0;
	pos++;
	do {
		c = *pos++;
		if ( !c ) {
			ParseError( "EOF inside quote" );
		}

		if ( c == '\n' ) {
			ParseError( "newline inside quote" );
		}

		if ( c == '\\' ) {
			c = *pos++;
			if ( !c ) {
				ParseError( "EOF inside quote" );
			}

			if ( c == 'n' ) {
				c = '\n';
			} else if ( c == '"' ) {
				c = '"';
			} else {
				ParseError( "Unknown escape char" );
			}
		} else if ( c == '"' ) {
			token[len] = 0;
			token_type = tt_immediate;
			immediate_type = &type_string;
			strcpy( immediate_string, token );
			return;
		}

		token[len] = c;
		len++;
		if ( len >= (int)sizeof( token ) - 1 ) {
			token[0] = 0;
			ParseError( "Token too large" );
		}
	} while ( 1 );
}

void Lexer::LexVector( void ) {
	int i;

	pos++;
	token_type = tt_immediate;
	immediate_type = &type_vector;
	for ( i = 0; i < 3; i++ ) {
		immediate_float[i] = LexNumber();
		LexWhitespace();
	}

	if ( *pos != '\'' ) {
		ParseError( "Bad vector" );
	}

	pos++;
}

void Lexer::LexEntity( void ) {
	int         c;
	int         len;
	TargetList *tlist;

	pos++;
	c = *pos;
	len = 0;
	do {
		token[len] = c;
		pos++;
		c = *pos;
		len++;
		if ( len >= (int)sizeof( token ) - 1 ) {
			token[0] = 0;
			ParseError( "Token too large" );
		}
	} while ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || c == '_' || ( c >= '0' && c <= '9' ) );
	token[len] = 0;

	token_type = tt_immediate;
	immediate_type = &type_entity;
	tlist = world->GetTargetList( str( token ), qtrue );
	if ( tlist ) {
		immediate_int = -tlist->listindex;
	} else {
		immediate_int = 0;
	}
}

void Lexer::LexPunctuation( void ) {
	char **pp;
	int    len;
	char  *p;

	token_type = tt_punct;

	for ( pp = pr_punctuation; *pp != NULL; pp++ ) {
		p = *pp;
		len = strlen( p );
		if ( !strncmp( p, pos, len ) ) {
			strcpy( token, p );
			if ( p[0] == '{' ) {
				bracelevel++;
			} else if ( p[0] == '}' ) {
				bracelevel--;
			}

			pos += len;
			return;
		}
	}

	ParseError( "Unknown punctuation" );
}

void Lexer::Lex( void ) {
	int c;

	token[0] = 0;
	if ( !pos ) {
		token_type = tt_eof;
		return;
	}

	LexWhitespace();
	c = *pos;
	if ( !c ) {
		token_type = tt_eof;
		return;
	}

	if ( c == '"' ) {
		LexString();
		return;
	}

	if ( c == '\'' ) {
		LexVector();
		return;
	}

	if ( ( c >= '0' && c <= '9' ) || ( c == '-' && pos[1] >= '0' && pos[1] <= '9' ) || ( c == '.' && pos[1] >= '0' && pos[1] <= '9' ) ) {
		token_type = tt_immediate;
		immediate_type = &type_float;
		immediate_float[0] = LexNumber();
		return;
	}

	if ( c == '$' ) {
		LexEntity();
		return;
	}

	if ( c == '#' ) {
		LexPreprocessor();
		return;
	}

	if ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || c == '_' ) {
		LexName();
		return;
	}

	LexPunctuation();
}

void Lexer::Expect( const char *string ) {
	if ( strcmp( string, token ) ) {
		ParseError( "expected %s, found %s", string, token );
	}

	Lex();
}

bool Lexer::Check( const char *string ) {
	if ( strcmp( string, token ) ) {
		return false;
	}

	Lex();
	return true;
}

char *Lexer::ParseName( void ) {
	static char ident[64];

	if ( token_type != tt_name ) {
		ParseError( "not a name" );
	}

	if ( strlen( token ) >= 63 ) {
		ParseError( "name too long" );
	}

	strcpy( ident, token );
	Lex();

	return ident;
}

void Lexer::SkipOutOfFunction( void ) {
	do {
		if ( !bracelevel ) {
			break;
		}

		Lex();
	} while ( token[0] );
}

void Lexer::SkipToSemicolon( void ) {
	do {
		if ( Check( ";" ) ) {
			break;
		}

		Lex();
	} while ( token[0] );
}

type_t *Lexer::ParseType( void ) {
	type_t *type;

	type = CheckType();
	if ( !type ) {
		ParseError( "\"%s\" is not a type", token );
	}

	Lex();
	return type;
}
