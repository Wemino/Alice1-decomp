//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Subclass of script that preprocesses labels
//

#include "script.h"
#include "gamescript.h"
#include "g_utils.h"
#include "level.h"

ScriptLibrarian ScriptLib;

CLASS_DECLARATION( Class, GameScriptMarker, NULL ) {
	{ NULL, NULL }
};

CLASS_DECLARATION( Class, ScriptLibrarian, NULL ) {
	{ NULL, NULL }
};
ScriptLibrarian::ScriptLibrarian() {
}

void ScriptLibrarian::Archive( Archiver &arc ) {
	GameScript *scr;
	int         i, num;

	Class::Archive( arc );

	if ( arc.Loading() ) {
		scripts.FreeObjectList();
	} else {
		num = scripts.NumObjects();
	}

	arc.ArchiveInteger( &num );

	for ( i = 1; i <= num; i++ ) {
		if ( arc.Saving() ) {
			scr = scripts.ObjectAt( i );
		} else {
			scr = new GameScript;
		}

		arc.ArchiveObject( scr );

		if ( arc.Loading() ) {
			scripts.AddObject( scr );
		}
	}

	arc.ArchiveString( &dialog_script );
	arc.ArchiveString( &game_script );
}

ScriptLibrarian::~ScriptLibrarian() {
	int i;
	int num;

	num = scripts.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		delete scripts.ObjectAt( i );
	}
}

void ScriptLibrarian::CloseScripts( void ) {
	int         i;
	GameScript *scr;

	// Clear out the game and dialog scripts
	SetGameScript( "" );
	SetDialogScript( "" );

	for ( i = scripts.NumObjects(); i > 0; i-- ) {
		scr = scripts.ObjectAt( i );
		scripts.RemoveObjectAt( i );
		if ( scr ) {
			delete scr;
		}
	}
}

void ScriptLibrarian::SetDialogScript( str scriptname ) {
	dialog_script = scriptname;
}

void ScriptLibrarian::SetGameScript( str scriptname ) {
	game_script = scriptname;
}

const char *ScriptLibrarian::GetGameScript( void ) {
	return game_script.c_str();
}

int ScriptLibrarian::HasGameScript( void ) {
	return !( game_script == "" );
}

GameScript *ScriptLibrarian::FindScript( const char *name ) {
	str         n;
	int         i;
	int         num;
	GameScript *scr;
	const char *scrname;

	// Convert all forward slashes to back slashes
	n = G_FixSlashes( name );
	num = scripts.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		scr = scripts.ObjectAt( i );
		scrname = scr->Filename();
		if ( scrname && ( scrname == n ) ) {
			return scr;
		}
	}

	return NULL;
}


GameScript *ScriptLibrarian::GetScript( const char *name ) {
	GameScript *scr;
	str         n;

	n = G_FixSlashes( name );
	if ( !n.length() ) {
		return NULL;
	}

	// see if we have an absolute path specified,
	// if we don't use the same path as the map file
	if ( !strchr( n.c_str(), '/' ) ) {
		int i;
		str mapname;

		mapname = "maps/";
		mapname += level.mapname;
		for ( i = mapname.length() - 1; i >= 0; i-- ) {
			if ( mapname[i] == '/' ) {
				// skip back over the '/'
				i++;
				mapname[i] = 0;
				break;
			}
		}

		mapname += n;
		// copy it back into the write string
		n = mapname;
	}

	scr = FindScript( n.c_str() );
	if ( !scr && ( gi.FS_ReadFile( n.c_str(), NULL, qfalse ) != -1 ) ) {
		scr = new GameScript();
		scr->LoadFile( n.c_str() );
		scripts.AddObject( scr );
	}

	return scr;
}

qboolean ScriptLibrarian::Goto( GameScript *scr, const char *name ) {
	const char *p;
	GameScript *s;
	str         n;

	p = strstr( name, "::" );
	if ( !p ) {
		return scr->Goto( name );
	} else {
		n = str( name, 0, p - name );
		if ( n == str( "dialog" ) ) {
			n = dialog_script;
		}
		s = GetScript( n.c_str() );
		if ( !s ) {
			return qfalse;
		}

		p += 2;
		if ( s->labelExists( p ) ) {
			scr->SetSourceScript( s );
			return scr->Goto( p );
		}
	}

	return qfalse;
}

qboolean ScriptLibrarian::labelExists( GameScript *scr, const char *name ) {
	const char *p;
	GameScript *s;
	str         n;

	// if we got passed a NULL than that means just run the script so of course it exists
	if ( !name ) {
		return qtrue;
	}

	p = strstr( name, "::" );
	if ( !p ) {
		return scr->labelExists( name );
	} else {
		n = str( name, 0, p - name );
		if ( n == str( "dialog" ) ) {
			n = dialog_script;
		}
		s = GetScript( n.c_str() );
		if ( !s ) {
			return qfalse;
		}

		p += 2;
		return s->labelExists( p );
	}
}

CLASS_DECLARATION( Script, GameScript, NULL ) {
	{ NULL, NULL }
};

GameScript::GameScript() {
	labelList = NULL;
	crc = 0;
	sourcescript = this;
}

GameScript::GameScript( GameScript *scr ) {
	crc = 0;
	labelList = NULL;
	SetSourceScript( scr );
}

GameScript::~GameScript() {
	Close();
}

void GameScript::Close( void ) {
	FreeLabels();
	Script::Close();
	sourcescript = this;
	crc = 0;
}

void GameScript::SetSourceScript( GameScript *scr ) {
	if ( scr != this ) {
		Close();

		sourcescript = scr->sourcescript;
		crc = sourcescript->crc;
		Parse( scr->buffer, scr->length, scr->Filename() );
	}
}

void GameScript::FreeLabels( void ) {
	int i;
	int num;

	if ( labelList ) {
		num = labelList->NumObjects();
		for ( i = 1; i <= num; i++ ) {
			delete labelList->ObjectAt( i );
		}

		delete labelList;
	}

	labelList = NULL;
}

void GameScript::LoadFile( const char *name ) {
	str n;

	// Convert all forward slashes to back slashes
	n = G_FixSlashes( name );

	sourcescript = this;
	Script::LoadFile( n.c_str() );
	FindLabels();

	crc = gi.CalcCRC( (const unsigned char *)buffer, length );
}

void GameScript::FindLabels( void ) {
	scriptmarker_t  mark;
	const char     *tok;
	script_label_t *label;
	int             len;

	FreeLabels();

	labelList = new Container<script_label_t *>;

	MarkPosition( &mark );

	Reset();

	while ( TokenAvailable( qtrue ) ) {
		tok = GetToken( qtrue );
		// see if it is a label
		if ( tok ) {
			len = strlen( tok );
			if ( ( len > 1 ) && tok[len - 1] == ':' ) {
				if ( !labelExists( tok ) ) {
					label = new script_label_t;
					MarkPosition( &label->pos );
					label->labelname = tok;
					labelList->AddObject( label );
				} else {
					warning( "FindLabels", "Duplicate labels %s\n", tok );
				}
			}
		}
	}

	RestorePosition( &mark );
}

qboolean GameScript::labelExists( const char *name ) {
	str             labelname;
	script_label_t *label;
	int             i;
	int             num;

	// if we got passed a NULL than that means just run the script so of course it exists
	if ( !name ) {
		return qtrue;
	}

	if ( !sourcescript->labelList ) {
		return qfalse;
	}

	labelname = name;
	if ( !labelname.length() ) {
		return qfalse;
	}

	if ( labelname[labelname.length() - 1] != ':' ) {
		labelname += ":";
	}

	num = sourcescript->labelList->NumObjects();
	for ( i = 1; i <= num; i++ ) {
		label = sourcescript->labelList->ObjectAt( i );
		if ( labelname == label->labelname ) {
			return qtrue;
		}
	}

	return qfalse;
}

qboolean GameScript::Goto( const char *name ) {
	str             labelname;
	script_label_t *label;
	int             i;
	int             num;

	if ( !sourcescript->labelList ) {
		return qfalse;
	}

	labelname = name;
	if ( !labelname.length() ) {
		return qfalse;
	}

	if ( labelname[labelname.length() - 1] != ':' ) {
		labelname += ":";
	}

	num = sourcescript->labelList->NumObjects();
	for ( i = 1; i <= num; i++ ) {
		label = sourcescript->labelList->ObjectAt( i );
		if ( labelname == label->labelname ) {
			RestorePosition( &label->pos );
			return qtrue;
		}
	}

	return qfalse;
}

void GameScript::Mark( GameScriptMarker *mark ) {
	assert( mark );
	assert( sourcescript );

	mark->filename = sourcescript->Filename();
	MarkPosition( &mark->scriptmarker );
}

void GameScript::Restore( GameScriptMarker *mark ) {
	// If we change this function, we must update the unarchive function as well
	GameScript *scr;

	assert( mark );

	scr = ScriptLib.FindScript( mark->filename.c_str() );
	if ( scr ) {
		SetSourceScript( scr );
	} else {
		LoadFile( mark->filename.c_str() );
	}

	RestorePosition( &mark->scriptmarker );
}

void GameScript::Archive( Archiver &arc ) {
	// Game scripts are unique in that we don't call our superclass to archive it's data.
	// Instead, we only read enough info to then initialize the script ourselves.
	GameScriptMarker mark;

	if ( arc.Saving() ) {
		arc.ArchiveUnsigned( &crc );
		Mark( &mark );
		arc.ArchiveObject( &mark );
	} else {
		unsigned    filecrc;
		GameScript *scr;

		arc.ArchiveUnsigned( &filecrc );
		arc.ArchiveObject( &mark );
		scr = ScriptLib.FindScript( mark.filename.c_str() );
		if ( scr ) {
			SetSourceScript( scr );
		} else {
			LoadFile( mark.filename.c_str() );
		}

		// Error out if CRCs have changed
		if ( filecrc != crc ) {
			gi.Error( ERR_DROP, "File '%s' has changed from when this savegame was written.  Load cancelled.\n", filename.c_str() );
		}

		RestorePosition( &mark.scriptmarker );
	}
}
