#include "soundpickerclass.h"
#include "ui_init.h"
#include "uiwidget3d.h"

SoundPickerClass::SoundPickerClass() {
	str         rootpath( "sound" );
	str         currentpath;
	const char *cvar;
	int         i;

	cvar = UI_GetCvarString( "ui_pickedsound", NULL );
	if ( cvar && *cvar ) {
		currentpath = cvar;
		i = currentpath.length() - 1;
		while ( i > 0 ) {
			if ( currentpath[i] == '/' ) {
				break;
			}
			i--;
		}

		currentpath = str( currentpath, 0, i + 1 );
	} else {
		currentpath = rootpath;
	}

	Setup( rootpath.c_str(), currentpath.c_str(), ".*" );
}

CLASS_DECLARATION( FilePickerClass, SoundPickerClass, NULL ) {
	{ NULL, NULL }
};
void SoundPickerClass::FileSelected( str &currentDirectory, str &partialName, str &fullname ) {
	uii.StartLocalSound( fullname.c_str() );
}

void SoundPickerClass::FileChosen( str &currentDirectory, str &partialName, str &fullname ) {
	uii.Cvar_Set( "ui_pickedsound", fullname.c_str() );
	CloseWindow();
}

