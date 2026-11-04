#ifndef __INTERPRETER_H__
#define __INTERPRETER_H__

#include "listener.h"
#include "program.h"

#define	MAX_STACK_DEPTH		32
#define	LOCALSTACK_SIZE		2048

typedef struct
{
	int          s;
	dfunction_t *f;
	int          stackbase;
} prstack_t;

class Interpreter : public Listener {
	friend class Event;

protected:
	prstack_t pr_stack[MAX_STACK_DEPTH];
	int       pr_depth;

	byte localstack_type[LOCALSTACK_SIZE];
	int  localstack[LOCALSTACK_SIZE];
	int  localstack_used;
	int  localstack_base;

	bool         pr_trace;
	dfunction_t *pr_xfunction;
	int          pr_xstatement;

	Program *program;
	int      instruction_pointer;

	bool           doneProcessing;
	bool           threadDying;
	Container<int> updateList;

public:
	int threadnum;

protected:
	str threadName;

	void   PrintStatement( dstatement_t *s );
	void   StackTrace( void );
	void   Profile( void );
	int    EnterFunction( dfunction_t *f );
	void   CleanupStack( int localstack_used, int oldstacktop );
	int    LeaveFunction( void );
	void   Reset( void );
	Event *EventForFunction( dfunction_t *func, int args );

public:
	Interpreter();
	~Interpreter();
	CLASS_PROTOTYPE( Interpreter );

	virtual void Archive( Archiver &arc );
	qboolean     labelExists( const char *label );
	qboolean     Goto( const char *label );
	qboolean     Setup( int num, const char *label );
	void         ThreadCall( Interpreter *source, dfunction_t *newf, int args );
	void         Execute( Event *ev );
	int          ThreadNum( void );
	void         SetThreadNum( int num );
	const char  *ThreadName( void );
	const char  *Filename( void );
	const char  *GlobalString( int ofs );
	const char  *GlobalStringNoContents( int ofs );
	virtual void DoMove( void );
	void         RunError( const char *error, ... );
};

inline int Interpreter::ThreadNum( void ) {
	return threadnum;
}

inline void Interpreter::SetThreadNum( int num ) {
	threadnum = num;
}

inline const char *Interpreter::ThreadName( void ) {
	return threadName.c_str();
}

inline const char *Interpreter::Filename( void ) {
	return program->GetFilename( program->statements[instruction_pointer].fileIndex );
}

#endif
