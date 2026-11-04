#ifndef __COMPILER_H__
#define __COMPILER_H__

#include "lexer.h"

typedef struct
{
	int code;
	int file;
	int file_line;
	int parm_ofs[MAX_PARMS];
} function_t;

class Compiler {
protected:
	def_t   *scope;
	Program *program;
	Lexer    lexer;

public:
	Compiler( Program &prg );
	def_t      *Expression( int priority );
	def_t      *Term( void );
	type_t     *ParseFunction( type_t *type, char ( *parm_names )[64], int *numparms );
	def_t      *ParseFunctionCall( def_t *func );
	def_t      *ParseObjectCall( def_t *func, def_t *obj );
	def_t      *Statement( opcode_t *op, def_t *var_a, def_t *var_b );
	bool        CompileFile( char *text, const char *filename, int index );
	def_t      *ParseImmediate( void );
	void        ParseFunctionDef( type_t *type, const char *name );
	def_t      *ParseValue( void );
	void        ParseVariableDef( type_t *type, const char *name );
	void        ParseStatement( void );
	void        ParseDefs( void );
	function_t *ParseImmediateStatements( function_t *f, type_t *type, char ( *parm_names )[64], int numparms );
};

#endif
