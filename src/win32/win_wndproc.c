#include <windows.h>

#include "q_shared.h"
#include "qcommon.h"
#include "keycodes.h"
#include "win_local.h"

WinVars_t g_wv;

#ifndef WM_MOUSEWHEEL
#define WM_MOUSEWHEEL (WM_MOUSELAST+1)  // message that will be supported by the OS
#endif

static UINT MSH_MOUSEWHEEL;

// Console variables that we need to access from this module
cvar_t *vid_xpos; // X coordinate of window position
cvar_t *vid_ypos; // Y coordinate of window position
cvar_t *r_fullscreen;

extern cvar_t *r_stipplelines;
extern cvar_t *s_Alice2URL;

static qboolean s_alttab_disabled;

static void WIN_EnableAltTab( void ) {
	if ( s_alttab_disabled ) {
		if ( !Q_stricmp( Cvar_VariableString( "arch" ), "winnt" ) ) {
			UnregisterHotKey( 0, 0 );
		} else {
			BOOL old;

			SystemParametersInfo( SPI_SCREENSAVERRUNNING, 0, &old, 0 );
		}

		s_alttab_disabled = qfalse;
	}
}

/*
==================
VID_AppActivate
==================
*/
static void VID_AppActivate( BOOL fActive, BOOL minimize ) {
	g_wv.isMinimized = minimize;

	Key_ClearStates(); // FIXME!!!

	// we don't want to act like we're active if we're minimized
	if ( fActive && !g_wv.isMinimized ) {
		g_wv.activeApp = qtrue;
	} else {
		g_wv.activeApp = qfalse;
	}

	// minimize/restore mouse-capture on demand
	if ( !g_wv.activeApp ) {
		IN_Activate( qfalse );
		S_MILES_Activate( qfalse );
		if ( r_fullscreen->integer ) {
			ShowWindow( g_wv.hWnd, SW_MINIMIZE );
		}
		GLimp_Activate( qfalse );
		SetThreadExecutionState( ES_CONTINUOUS );
	} else {
		IN_Activate( qtrue );
		S_MILES_Activate( qtrue );
		GLimp_Activate( qtrue );
		SetThreadExecutionState( ES_CONTINUOUS | ES_DISPLAY_REQUIRED );
		SetForegroundWindow( g_wv.hWnd );
		ShowWindow( g_wv.hWnd, SW_RESTORE );
	}
}

//==========================================================================

/*
=======
MapKey

Map from windows to quake keynums
=======
*/
static int MapKey( int key ) {
	if ( key == VK_LBUTTON ) {
		return K_MOUSE1;
	}

	if ( key == VK_RBUTTON ) {
		return K_MOUSE2;
	}

	if ( key == VK_MBUTTON ) {
		return K_MOUSE3;
	}

	if ( key == VK_XBUTTON1 ) {
		return K_MOUSE4;
	}

	if ( key == VK_XBUTTON2 ) {
		return K_MOUSE5;
	}

	if ( key == VK_BACK ) {
		return K_BACKSPACE;
	}

	if ( key == VK_TAB ) {
		return K_TAB;
	}

	if ( key == VK_RETURN ) {
		return K_ENTER;
	}

	if ( key == VK_SHIFT ) {
		return K_SHIFT;
	}

	if ( key == VK_CONTROL ) {
		return K_CTRL;
	}

	if ( key == VK_MENU ) {
		return K_ALT;
	}

	if ( key == VK_PAUSE ) {
		return K_PAUSE;
	}

	if ( key == VK_CAPITAL ) {
		return K_CAPSLOCK;
	}

	if ( key == VK_ESCAPE ) {
		return K_ESCAPE;
	}

	if ( key == VK_SPACE ) {
		return K_SPACE;
	}

	if ( key == VK_PRIOR ) {
		return K_PGUP;
	}

	if ( key == VK_NEXT ) {
		return K_PGDN;
	}

	if ( key == VK_LEFT ) {
		return K_LEFTARROW;
	}

	if ( key == VK_UP ) {
		return K_UPARROW;
	}

	if ( key == VK_RIGHT ) {
		return K_RIGHTARROW;
	}

	if ( key == VK_DOWN ) {
		return K_DOWNARROW;
	}

	if ( key == VK_INSERT ) {
		return K_INS;
	}

	if ( key == VK_DELETE ) {
		return K_DEL;
	}

	if ( key >= '0' && key <= '9' ) {
		return key;
	}

	if ( key >= 'A' && key <= 'Z' ) {
		return key + 'a' - 'A';
	}

	if ( key == VK_NUMPAD0 ) {
		return K_KP_INS;
	}

	if ( key == VK_NUMPAD1 ) {
		return K_KP_END;
	}

	if ( key == VK_NUMPAD2 ) {
		return K_KP_DOWNARROW;
	}

	if ( key == VK_NUMPAD3 ) {
		return K_KP_PGDN;
	}

	if ( key == VK_NUMPAD4 ) {
		return K_KP_LEFTARROW;
	}

	if ( key == VK_NUMPAD5 ) {
		return K_KP_5;
	}

	if ( key == VK_NUMPAD6 ) {
		return K_KP_RIGHTARROW;
	}

	if ( key == VK_NUMPAD7 ) {
		return K_KP_HOME;
	}

	if ( key == VK_NUMPAD8 ) {
		return K_KP_UPARROW;
	}

	if ( key == VK_NUMPAD9 ) {
		return K_KP_PGUP;
	}

	if ( key == VK_MULTIPLY ) {
		return K_KP_STAR;
	}

	if ( key == VK_ADD ) {
		return K_KP_PLUS;
	}

	if ( key == VK_SUBTRACT ) {
		return K_KP_MINUS;
	}

	if ( key == VK_DECIMAL ) {
		return K_KP_DEL;
	}

	if ( key == VK_DIVIDE ) {
		return K_KP_SLASH;
	}

	if ( key == VK_F1 ) {
		return K_F1;
	}

	if ( key == VK_F2 ) {
		return K_F2;
	}

	if ( key == VK_F3 ) {
		return K_F3;
	}

	if ( key == VK_F4 ) {
		return K_F4;
	}

	if ( key == VK_F5 ) {
		return K_F5;
	}

	if ( key == VK_F6 ) {
		return K_F6;
	}

	if ( key == VK_F7 ) {
		return K_F7;
	}

	if ( key == VK_F8 ) {
		return K_F8;
	}

	if ( key == VK_F9 ) {
		return K_F9;
	}

	if ( key == VK_F10 ) {
		return K_F10;
	}

	if ( key == VK_F11 ) {
		return K_F11;
	}

	if ( key == VK_F12 ) {
		return K_F12;
	}

	if ( key == VK_NUMLOCK ) {
		return K_KP_NUMLOCK;
	}

	if ( MapVirtualKey( key, MAPVK_VK_TO_VSC ) == 0x29 ) {
		return '`';
	}

	return 0;
}

/*
====================
MainWndProc

main window procedure
====================
*/
LONG WINAPI MainWndProc(
	HWND   hWnd,
	UINT   uMsg,
	WPARAM wParam,
	LPARAM lParam ) {
	static UINT uQueryCancelAutoPlay;
	static int  wheelDelta;
	int         key;

	if ( !uQueryCancelAutoPlay ) {
		uQueryCancelAutoPlay = RegisterWindowMessage( "QueryCancelAutoPlay" );
	} else if ( uMsg == uQueryCancelAutoPlay ) {
		return 1;
	}

	if ( uMsg == MSH_MOUSEWHEEL ) {
		if ( ( (int)wParam ) > 0 ) {
			Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MWHEELUP, qtrue, 0, NULL );
			Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MWHEELUP, qfalse, 0, NULL );
		} else {
			Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MWHEELDOWN, qtrue, 0, NULL );
			Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MWHEELDOWN, qfalse, 0, NULL );
		}
		return DefWindowProc( hWnd, uMsg, wParam, lParam );
	}

	switch ( uMsg ) {
	case WM_MOUSEWHEEL:
		if ( ( (short)HIWORD( wParam ) > 0 ) != ( wheelDelta > 0 ) ) {
			wheelDelta = 0;
		}
		wheelDelta += (short)HIWORD( wParam );
		for ( ; wheelDelta >= WHEEL_DELTA; wheelDelta -= WHEEL_DELTA ) {
			Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MWHEELUP, qtrue, 0, NULL );
			Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MWHEELUP, qfalse, 0, NULL );
		}
		for ( ; wheelDelta <= -WHEEL_DELTA; wheelDelta += WHEEL_DELTA ) {
			Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MWHEELDOWN, qtrue, 0, NULL );
			Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MWHEELDOWN, qfalse, 0, NULL );
		}
		break;

	case WM_CREATE:

		g_wv.hWnd = hWnd;

		vid_xpos = Cvar_Get( "vid_xpos", "3", CVAR_ARCHIVE );
		vid_ypos = Cvar_Get( "vid_ypos", "22", CVAR_ARCHIVE );
		r_fullscreen = Cvar_Get( "r_fullscreen", "0", CVAR_ARCHIVE | CVAR_LATCH );
		r_stipplelines = Cvar_Get( "r_stipplelines", "1", CVAR_ARCHIVE );
		s_Alice2URL = Cvar_Get( "s_Alice2URL", "..\\..\\Alice2\\Binaries\\Win32\\AliceMadnessReturns.exe", CVAR_ARCHIVE );

		MSH_MOUSEWHEEL = RegisterWindowMessage( "MSWHEEL_ROLLMSG" );

		break;
#if 0
	case WM_DISPLAYCHANGE:
		Com_DPrintf( "WM_DISPLAYCHANGE\n" );
		// we need to force a vid_restart if the user has changed
		// their desktop resolution while the game is running,
		// but don't do anything if the message is a result of
		// our own calling of ChangeDisplaySettings
		if ( com_insideVidInit ) {
			break;		// we did this on purpose
		}
		// something else forced a mode change, so restart all our gl stuff
		Cbuf_AddText( "vid_restart\n" );
		break;
#endif
	case WM_DESTROY:
		// let sound and input know about this?
		g_wv.hWnd = NULL;
		if ( r_fullscreen->integer ) {
			WIN_EnableAltTab();
		}
		break;

	case WM_CLOSE:
		Cbuf_ExecuteText( EXEC_NOW, "quit" );
		break;

	case WM_ACTIVATE: {
		int fActive, fMinimized;

		fActive = LOWORD( wParam );
		fMinimized = (BOOL)HIWORD( wParam );

		VID_AppActivate( fActive != WA_INACTIVE, fMinimized );
	}
		break;

	case WM_MOVE: {
		int  xPos, yPos;
		RECT r;
		int  style;

		if ( !r_fullscreen->integer && !IsIconic( hWnd ) ) {
			xPos = (short)LOWORD( lParam ); // horizontal position
			yPos = (short)HIWORD( lParam ); // vertical position

			r.left = 0;
			r.top = 0;
			r.right = 1;
			r.bottom = 1;

			style = GetWindowLong( hWnd, GWL_STYLE );
			AdjustWindowRect( &r, style, FALSE );

			Cvar_SetValue( "vid_xpos", xPos + r.left );
			Cvar_SetValue( "vid_ypos", yPos + r.top );
			vid_xpos->modified = qfalse;
			vid_ypos->modified = qfalse;
			if ( g_wv.activeApp ) {
				IN_Activate( qtrue );
				IN_ChangeResolution();
			}
		}
	}
		break;

		// this is complicated because Win32 seems to pack multiple mouse events into
		// one update sometimes, so we always check all states and look for events
	case WM_LBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_RBUTTONDOWN:
	case WM_RBUTTONUP:
	case WM_MBUTTONDOWN:
	case WM_MBUTTONUP:
	case WM_XBUTTONDOWN:
	case WM_XBUTTONUP:
	case WM_MOUSEMOVE: {
		int temp;

		temp = 0;

		if ( wParam & MK_LBUTTON )
			temp |= 1;

		if ( wParam & MK_RBUTTON )
			temp |= 2;

		if ( wParam & MK_MBUTTON )
			temp |= 4;

		if ( wParam & MK_XBUTTON1 )
			temp |= 8;

		if ( wParam & MK_XBUTTON2 )
			temp |= 16;

		IN_MouseEvent( temp );
	}
		break;

	case WM_INPUT:
		IN_RawMouseEvent( (HRAWINPUT)lParam );
		break;

	case WM_SYSCOMMAND:
		if ( wParam == SC_SCREENSAVE || wParam == SC_KEYMENU )
			return 0;
		break;

	case WM_SYSKEYDOWN:
		if ( wParam == 13 ) {
			if ( r_fullscreen && !( lParam & ( 1 << 30 ) ) ) {
				Cvar_SetValue( "r_fullscreen", !r_fullscreen->integer );
				Cbuf_AddText( "vid_restart\n" );
			}
			return 0;
		}
		if ( wParam == VK_F4 ) {
			Cbuf_ExecuteText( EXEC_NOW, "quit" );
			return 0;
		}
		// fall through
	case WM_KEYDOWN:
		if ( wParam == VK_PROCESSKEY ) {
			wParam = MapVirtualKey( ( lParam >> 16 ) & 0xff, MAPVK_VSC_TO_VK );
		}
		key = MapKey( wParam );
		if ( ( key == K_ESCAPE || key == K_ENTER || key == K_SPACE ) && ( lParam & ( 1 << 30 ) ) ) {
			break;
		}
		if ( key ) {
			UI_SetControllerMenus( qfalse );
			Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, key, qtrue, 0, NULL );
		}
		break;

	case WM_SYSKEYUP:
	case WM_KEYUP:
		key = MapKey( wParam );
		if ( key ) {
			Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, key, qfalse, 0, NULL );
		}
		break;

	case WM_CHAR:
		if ( ( ( lParam >> 16 ) & 0xff ) != 0x29 ) {
			Sys_QueEvent( g_wv.sysMsgTime, SE_CHAR, wParam, 0, 0, NULL );
		}
		break;
	}

	return DefWindowProc( hWnd, uMsg, wParam, lParam );
}
