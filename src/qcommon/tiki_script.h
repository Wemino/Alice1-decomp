#ifndef __TIKI_SCRIPT_H__
#define __TIKI_SCRIPT_H__

#define	MAXTOKEN	256
#define	MAXMACROS	48

typedef struct
{
	char name[MAXTOKEN];
	char macro[MAXTOKEN];
} tiki_macro_t;

class TikiScript {
protected:
	int          error;
	qboolean     tokenready;
	TikiScript  *include;
	TikiScript  *parent;
	char         filename[MAXTOKEN];
	const char  *script_p;
	const char  *end_p;
	tiki_macro_t macros[MAXMACROS];
	int          nummacros;
	int          line;
	char         token[MAXTOKEN];

	qboolean releaseBuffer;

public:
	const char *buffer;
	int         length;

	TikiScript();
	~TikiScript();
	void        Uninclude( void );
	void        Close( void );
	const char *Filename( void );
	int         GetLineNumber( void );
	void        Reset( void );
	qboolean    SkipToEOL( void );
	void        CheckOverflow( void );
	void        SkipWhiteSpace( qboolean crossline );
	qboolean    AtComment( void );
	qboolean    AtExtendedComment( void );
	qboolean    AtCommand( void );
	void        SkipExtendedComment( void );
	void        SkipNonToken( qboolean crossline );
	qboolean    TokenAvailable( qboolean crossline );
	qboolean    CommentAvailable( qboolean crossline );
	qboolean    Completed( void );
	void        UnGetToken( void );
	const char *Token( void );
	qboolean    AtString( qboolean crossline );
	const char *GetToken( qboolean crossline );
	const char *GetLine( qboolean crossline );
	const char *GetRaw( void );
	const char *GetString( qboolean crossline );
	qboolean    GetSpecific( const char *string );
	int         GetInteger( qboolean crossline );
	double      GetDouble( qboolean crossline );
	float       GetFloat( qboolean crossline );
	void        GetVector( qboolean crossline, vec3_t vec );
	int         LinesInFile( void );
	void        Parse( const char *data, int length, const char *name );
	qboolean    LoadFile( const char *name, qboolean quiet );
	void        AddMacro( const char *name, const char *macro );
	const char *FindMacro( const char *name );
	qboolean    ProcessCommand( qboolean crossline );
};

#endif
