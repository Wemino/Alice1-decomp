#include "uiwidget3d.h"
#include "ui_init.h"
#include "ulist.h"
#include "uiwindowmanager.h"

class uiGlobals_s : public UList<str> {
public:
	UIFont *font;
	str     lastMenu;
};

uiGlobals_s ui;

uiimport_t uii;

void UIE_ResolutionChanged( void ) {
	uWinMan.setFrame( UIRect2D( 0, 0, uii.vidWidth, uii.vidHeight ) );
	uWinMan.RegisterShadersFromList();
}

void UI_GetMouseState( int *x, int *y, int *buttons ) {
	if ( x ) {
		*x = uii.mouseX;
	}

	if ( y ) {
		*y = uii.mouseY;
	}

	if ( buttons ) {
		*buttons = uii.mouseButtons;
	}
}

int UI_GetCvarInt( const char *name, int def ) {
	cvar_t *cvar;

	cvar = uii.Cvar_Find( name );
	if ( !cvar ) {
		return def;
	}

	if ( cvar->latchedString ) {
		return atoi( cvar->latchedString );
	}

	return cvar->integer;
}

float UI_GetCvarFloat( const char *name, float def ) {
	cvar_t *cvar;
	float   value;

	cvar = uii.Cvar_Find( name );
	if ( !cvar ) {
		return def;
	}

	if ( cvar->latchedString ) {
		value = atoi( cvar->latchedString );
	} else {
		value = cvar->value;
	}

	return value;
}

const char *UI_GetCvarString( const char *name, const char *defval ) {
	return uii.Cvar_Get( name, defval );
}

cvar_t *UI_FindCvar( const char *name ) {
	return uii.Cvar_Find( name );
}

void UI_SetCvarInt( const char *name, int value ) {
	char s[16];

	sprintf( s, "%d", value );
	uii.Cvar_Set( name, s );
}

void UI_SetCvarFloat( const char *name, float value ) {
	char s[16];

	sprintf( s, "%f", value );
	uii.Cvar_Set( name, s );
}

void UI_Init( void ) {
	ui.font = new UIFont;
	uWinMan.Init( UIRect2D( 0, 0, uii.vidWidth, uii.vidHeight ), "courier-14" );
	uWinMan.setBackgroundColor( UColor( 0, 0, 0, 0 ), true );
}

extern "C" float UI_GetWidthScale( void ) {
	if ( uii.wideScreen ) {
		return uii.vidHeight / 480.0;
	}

	return uii.vidWidth / 640.0;
}

extern "C" float UI_GetHeightScale( void ) {
	return uii.vidHeight / 480.0;
}

extern "C" float UI_GetWidthOffset( void ) {
	if ( uii.wideScreen ) {
		return ( uii.vidWidth - uii.vidHeight * 4 / 3 ) / 2;
	}

	return 0;
}

void UI_Shutdown( void ) {
	if ( ui.font ) {
		delete ui.font;
		ui.font = NULL;
	}

	uWinMan.Shutdown();
}

void UIE_AddFileToList( const char *name ) {
	ui.AddTail( str( name ) );
}

void UI_ListFiles( const char *filespec ) {
	ui.RemoveAllItems();
	uii.ListFiles( filespec );
}

void UI_InitExports( void ) {
	uii.AddFileToList = UIE_AddFileToList;
	uii.ResolutionChanged = UIE_ResolutionChanged;
	uii.Init = UI_Init;
	uii.Shutdown = UI_Shutdown;
}

int pointsDiffer( const UIPoint2D *a, const UIPoint2D *b ) {
	return ( a->x != b->x ) || ( a->y != b->y );
}
