#ifndef __LEXER_H__
#define __LEXER_H__

#include "program.h"

extern type_t type_void;
extern type_t type_string;
extern type_t type_float;
extern type_t type_vector;
extern type_t type_entity;
extern type_t type_function;

extern def_t def_void;
extern def_t def_string;
extern def_t def_float;
extern def_t def_vector;
extern def_t def_entity;
extern def_t def_function;

typedef enum {
	tt_eof,
	tt_name,
	tt_punct,
	tt_immediate,
	tt_preprocessor
} token_type_t;

class Lexer {
	friend class Compiler;

protected:
	int          line;
	const char  *pos;
	const char  *linestart;
	int          bracelevel;
	char         token[2048];
	token_type_t token_type;
	type_t      *immediate_type;
	union {
		int   immediate_int;
		float immediate_float[3];
	};
	char     immediate_string[2048];
	Program *program;
	bool     threadCall;
	int      fileIndex;

public:
	Lexer( Program &prg );
	void    ParseError( const char *error, ... );
	void    NewLine( void );
	void    LexWhitespace( void );
	float   LexNumber( void );
	void    LexName( void );
	void    LexPreprocessor( void );
	void    LexString( void );
	void    LexVector( void );
	void    LexPunctuation( void );
	void    Expect( const char *string );
	type_t *ParseType( void );
	type_t *CheckType( void );
	void    LexEntity( void );
	void    Lex( void );
	bool    Check( const char *string );
	void    SkipOutOfFunction( void );
	void    SkipToSemicolon( void );
	char   *ParseName( void );
	int     GetLineNumber( void );
	void    SetSource( const char *buffer );
};

inline int Lexer::GetLineNumber( void ) {
	return line;
}

inline void Lexer::SetSource( const char *buffer ) {
	pos = buffer;
	line = 0;
	NewLine();
}

#endif
