//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Subclass of script that preprocesses labels
//

#ifndef __GAMESCRIPT_H__
#define __GAMESCRIPT_H__

#include "class.h"
#include "script.h"

typedef struct script_label_t {
	scriptmarker_t pos;
	str            labelname;
} script_label_t;

class GameScript;

class GameScriptMarker : public Class {
public:
	CLASS_PROTOTYPE( GameScriptMarker );

	str            filename;
	scriptmarker_t scriptmarker;
	virtual void   Archive( Archiver &arc );
};

inline void GameScriptMarker::Archive( Archiver &arc ) {
	// Game scripts are unique in that we don't call our superclass to archive it's data.
	// Instead, we only read enough info to then initialize the script ourselves.
	arc.ArchiveString( &filename );
	arc.ArchiveBoolean( &scriptmarker.tokenready );
	arc.ArchiveInteger( &scriptmarker.offset );
	arc.ArchiveInteger( &scriptmarker.line );
	arc.ArchiveRaw( scriptmarker.token, sizeof( scriptmarker.token ) );
}

class GameScript : public Script {
protected:
	Container<script_label_t *> *labelList;
	GameScript                  *sourcescript;
	unsigned                     crc;

public:
	GameScript();
	GameScript( GameScript *scr );
	~GameScript();
	CLASS_PROTOTYPE( GameScript );

	void         Close( void );
	void         FreeLabels( void );
	void         LoadFile( const char *filename );
	qboolean     labelExists( const char *name );
	void         FindLabels( void );
	void         SetSourceScript( GameScript *scr );
	void         Mark( GameScriptMarker *mark );
	virtual void Archive( Archiver &arc );
	qboolean     Goto( const char *name );
	void         Restore( GameScriptMarker *mark );
};

class ScriptLibrarian : public Class {
protected:
	Container<GameScript *> scripts;
	str                     dialog_script;
	str                     game_script;

public:
	ScriptLibrarian();
	~ScriptLibrarian();
	CLASS_PROTOTYPE( ScriptLibrarian );

	void         SetDialogScript( str scriptname );
	const char  *GetGameScript( void );
	int          HasGameScript( void );
	GameScript  *FindScript( const char *name );
	GameScript  *GetScript( const char *name );
	qboolean     Goto( GameScript *scr, const char *name );
	qboolean     labelExists( GameScript *scr, const char *name );
	void         SetGameScript( str scriptname );
	void         CloseScripts( void );
	virtual void Archive( Archiver &arc );
};

extern ScriptLibrarian ScriptLib;

#endif
