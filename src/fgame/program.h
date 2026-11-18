#ifndef __PROGRAM_H__
#define __PROGRAM_H__

#include "class.h"
#include "str.h"
#include "container.h"

class localstr_t {
public:
	localstr_t() : inuse( false ) {}
	bool inuse;
	str  value;
};

typedef enum {
	ev_void,
	ev_string,
	ev_float,
	ev_vector,
	ev_entity,
	ev_function
} etype_t;

#define	MAX_REGS			16384
#define	MAX_STATEMENTS		65536
#define	MAX_FUNCTIONS		2048
#define	MAX_PARMS			16

typedef struct statement_s {
	unsigned short op;
	short          a;
	short          b;
	short          c;
	unsigned short linenumber;
	unsigned short fileIndex;
} dstatement_t;

class def_t;

typedef struct
{
	const char *name;
	const char *opname;
	float       priority;
	bool        right_associative;
	def_t      *type_a;
	def_t      *type_b;
	def_t      *type_c;
} opcode_t;

extern opcode_t pr_opcodes[];
extern int      type_size[8];

typedef union eval_s {
	int   string;
	float _float;
	float vector[3];
	int   function;
	int   _int;
	int   edict;
} eval_t;

#define	OFS_RETURN			1

enum {
	OP_DONE,
	OP_INC_F,
	OP_DEC_F,
	OP_MUL_F,
	OP_MUL_V,
	OP_MUL_FV,
	OP_MUL_VF,
	OP_DIV_F,
	OP_ADD_F,
	OP_ADD_V,
	OP_ADD_S,
	OP_ADD_FS,
	OP_ADD_SF,
	OP_SUB_F,
	OP_SUB_V,

	OP_EQ_F,
	OP_EQ_V,
	OP_EQ_S,
	OP_EQ_E,
	OP_EQ_FNC,

	OP_NE_F,
	OP_NE_V,
	OP_NE_S,
	OP_NE_E,
	OP_NE_FNC,

	OP_LE,
	OP_GE,
	OP_LT,
	OP_GT,

	OP_STORE_F,
	OP_STORE_V,
	OP_STORE_S,
	OP_STORE_ENT,
	OP_STORE_FNC,
	OP_STORE_FTOS,

	OP_MULSTORE_F,
	OP_DIVSTORE_F,
	OP_ADDSTORE_F,
	OP_SUBSTORE_F,
	OP_BITANDSTORE,
	OP_BITORSTORE,

	OP_RETURN,
	OP_NOT_F,
	OP_NOT_V,
	OP_NOT_S,
	OP_NOT_ENT,
	OP_NOT_FNC,
	OP_IF,
	OP_IFNOT,
	OP_CALL,
	OP_CALL_OBJ,
	OP_THREAD,
	OP_PUSH_F,
	OP_PUSH_V,
	OP_PUSH_S,
	OP_PUSH_ENT,
	OP_PUSH_FNC,
	OP_PUSH_FTOS,
	OP_GOTO,
	OP_AND,
	OP_OR,

	OP_BITAND,
	OP_BITOR
};

class dfunction_t : public Class {
public:
	int  eventnum;
	int  first_statement;
	int  parm_start;
	int  parm_total;
	int  locals;
	int  profile;
	str  s_name;
	str  s_file;
	int  maxparms;
	int  numparms;
	byte parm_size[MAX_PARMS];
	byte parm_type[MAX_PARMS];

	int GetEventNum( void );
	int GetParmBits( void );
	int GetMaxParms( void );

	CLASS_PROTOTYPE( dfunction_t );

	virtual void Archive( Archiver &arc );
};

class type_t : public Class {
public:
	etype_t type;
	def_t  *def;
	type_t *next;
	type_t *aux_type;
	int     num_parms;
	int     min_parms;
	type_t *parm_types[MAX_PARMS];

	type_t() {}
	type_t( etype_t t, def_t *d, type_t *n = NULL, type_t *aux = NULL ) {
		type = t;
		def = d;
		next = n;
		aux_type = aux;
	}

	CLASS_PROTOTYPE( type_t );

	virtual void Archive( Archiver &arc );
};

class def_t : public Class {
public:
	def_t();
	def_t( type_t *t, const str &n );
	type_t *type;
	str     name;
	def_t  *next;
	int     ofs;
	int     localofs;
	def_t  *scope;
	int     initialized;

	CLASS_PROTOTYPE( def_t );

	virtual void Archive( Archiver &arc );
};

class Program : public Class {
public:
	Program();
	~Program();
	CLASS_PROTOTYPE( Program );

	def_t         *pr_global_defs[MAX_REGS];
	float          pr_globals[MAX_REGS];
	int            numpr_globals;
	int            locals_start;
	int            locals_end;
	localstr_t     strings[1024];
	dstatement_t   statements[MAX_STATEMENTS];
	int            numstatements;
	dfunction_t    functions[MAX_FUNCTIONS];
	int            numfunctions;
	type_t        *types;
	def_t          def_head;
	def_t         *def_tail;
	int            pr_error_count;
	Container<str> filenames;
	str            s_file;

	const char  *GetFilename( int num );
	virtual void Archive( Archiver &arc );
	int          AllocString( void );
	int          CopyString( const char *string );
	int          CountUsedStrings( void );
	localstr_t  &StringAt( int index );
	type_t      *FindType( type_t *type );
	float        GetFloat( int ofs );
	int          getInteger( int ofs );
	const char  *getString( int ofs );
	int          getFunction( int ofs );
	void         setFunction( int ofs, int value );
	void         FreeString( int index );
	void         FreeData( void );
	int          findFunction( const char *name );
	void         Compile( const char *filename );
	bool         FinishCompilation( void );
	void         Load( const char *filename );
	def_t       *GetDef( type_t *type, const char *name, def_t *scope, bool allocate, class Lexer *lexer );
	void         CreateDefForEvent( class Event *ev );
	def_t       *BeginCompilation( void );
	void         setInteger( int ofs, int value );
	void         setEntity( int ofs, Entity *ent );
	void         setString( int ofs, const char *text );
	void         setFloat( int ofs, float value );
	void         setVector( int ofs, const Vector &value );
	void         CreateEventDefs( void );
};

inline const char *Program::GetFilename( int num ) {
	return filenames.ObjectAt( num ).c_str();
}

inline void Program::setInteger( int ofs, int value ) {
	*(int *)&pr_globals[ofs] = value;
}

inline void Program::setString( int ofs, const char *text ) {
	strings[ofs].value = text;
}

inline void Program::setFloat( int ofs, float value ) {
	pr_globals[ofs] = value;
}

inline void Program::setVector( int ofs, const Vector &value ) {
	*(Vector *)&pr_globals[ofs] = value;
}

inline float Program::GetFloat( int ofs ) {
	return pr_globals[ofs];
}

inline const char *Program::getString( int ofs ) {
	return strings[*(int *)&pr_globals[ofs]].value.c_str();
}

inline int Program::getInteger( int ofs ) {
	return *(int *)&pr_globals[ofs];
}

inline int Program::getFunction( int ofs ) {
	return *(int *)&pr_globals[ofs];
}

inline void Program::setFunction( int ofs, int value ) {
	*(int *)&pr_globals[ofs] = value;
}

extern Program program;
extern str     resultstring;
extern str     immediatestring;

#endif
