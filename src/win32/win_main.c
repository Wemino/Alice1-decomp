// win_main.c

#include <windows.h>
#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <float.h>

#include "q_shared.h"
#include "qcommon.h"
#include "win_local.h"
#include "snd_public.h"

static char		sys_cmdline[MAX_STRING_CHARS];

__declspec( dllexport ) DWORD NvOptimusEnablement = 1;
__declspec( dllexport ) int AmdPowerXpressRequestHighPerformance = 1;

/*
==================
Sys_BeginProfiling
==================
*/
void Sys_BeginProfiling( void ) {
	// this is just used on the mac build
}

/*
=============
Sys_Error

Show the early console as an error dialog
=============
*/
void Sys_Error( const char *error, ... ) {
	va_list		argptr;
	char		text[4096];
    MSG        msg;

	va_start (argptr, error);
	vsprintf (text, error, argptr);
	va_end (argptr);

	Conbuf_AppendText( text );
	Conbuf_AppendText( "\n" );

	Sys_SetErrorText( text );
	Sys_ShowConsole( 1, qtrue );

	timeEndPeriod( 1 );

	IN_Shutdown();

	// wait for the user to quit
	while ( 1 ) {
		if (!GetMessage (&msg, NULL, 0, 0))
			Com_Quit_f ();
		TranslateMessage (&msg);
      	DispatchMessage (&msg);
	}

	Sys_DestroyConsole();

	exit (1);
}

/*
==============
Sys_Quit
==============
*/
void Sys_Quit( void ) {
	timeEndPeriod( 1 );
	IN_Shutdown();
	Sys_DestroyConsole();

	if ( com_launchAlice2 ) {
		Com_OpenAlice2URL();
	}

	Z_Shutdown();

	exit (0);
}

/*
==============
Sys_Print
==============
*/
void Sys_Print( const char *msg ) {
	Conbuf_AppendText( msg );
}

void Sys_DebugPrint( const char *msg ) {
	OutputDebugString( msg );
}


/*
==============
Sys_Mkdir
==============
*/
void Sys_Mkdir( const char *path ) {
	_mkdir (path);
}

/*
==============
Sys_Cwd
==============
*/
char *Sys_Cwd( void ) {
	static char cwd[MAX_OSPATH];

	_getcwd( cwd, sizeof( cwd ) - 1 );
	cwd[MAX_OSPATH-1] = 0;

	return cwd;
}

char *Sys_GetInstallPath( void );

/*
==============
Sys_DefaultCDPath
==============
*/
char *Sys_DefaultCDPath( void ) {
	static qboolean	init = qfalse;
	static char		cdpath[MAX_OSPATH];
	char			*path;

	if ( !init ) {
		init = qtrue;
		path = Sys_GetInstallPath();
		if ( path ) {
			strcpy( cdpath, path );
		} else {
			cdpath[0] = 0;
		}
	}

	return cdpath;
}

/*
==============
Sys_DefaultBasePath
==============
*/
char *Sys_DefaultBasePath( void ) {
	return Sys_Cwd();
}

qboolean SaveRegistryInfo( qboolean user, const char *pszName, void *pvBuf, DWORD lSize ) {
	HKEY	hKey;
	LONG	result;

	if ( user ) {
		result = RegCreateKey( HKEY_CURRENT_USER, "Software\\EA\\Alice", &hKey );
	} else {
		result = RegCreateKey( HKEY_LOCAL_MACHINE, "Software\\EA\\Alice", &hKey );
	}
	if ( result != ERROR_SUCCESS ) {
		return qfalse;
	}
	result = RegSetValueEx( hKey, pszName, 0, REG_BINARY, pvBuf, lSize );
	RegCloseKey( hKey );
	return result == ERROR_SUCCESS;
}

qboolean LoadRegistryInfo( qboolean user, const char *pszName, void *pvBuf, DWORD *plSize ) {
	HKEY	hKey;
	DWORD	type;
	DWORD	len;
	LONG	result;

	if ( !plSize ) {
		plSize = &len;
	}
	if ( user ) {
		result = RegOpenKey( HKEY_CURRENT_USER, "Software\\EA\\Alice", &hKey );
	} else {
		result = RegOpenKey( HKEY_LOCAL_MACHINE, "Software\\EA\\Alice", &hKey );
	}
	if ( result != ERROR_SUCCESS ) {
		return qfalse;
	}
	result = RegQueryValueEx( hKey, pszName, NULL, &type, pvBuf, plSize );
	RegCloseKey( hKey );
	return result == ERROR_SUCCESS;
}

/*
==============================================================

DIRECTORY SCANNING

==============================================================
*/

#define	MAX_FOUND_FILES	0x1000

char **Sys_ListFiles( const char *directory, const char *extension, int *numfiles ) {
	char		search[MAX_OSPATH];
	int			nfiles;
	char		**listCopy;
	char		*list[MAX_FOUND_FILES];
	struct _finddata_t findinfo;
	int			findhandle;
	int			flag;
	int			i;

	if ( !extension) {
		extension = "";
	}

	// passing a slash as extension will find directories
	if ( extension[0] == '/' && extension[1] == 0 ) {
		extension = "";
		flag = 0;
	} else {
		flag = _A_SUBDIR;
	}

	if ( flag && !strcmp( extension, "" ) ) {
		strcpy( search, directory );
	} else {
		Com_sprintf( search, sizeof(search), "%s\\*%s", directory, extension );
	}

	// search
	nfiles = 0;

	findhandle = _findfirst (search, &findinfo);
	if (findhandle == -1) {
		*numfiles = 0;
		return NULL;
	}

	do {
		if ( flag ^ ( findinfo.attrib & _A_SUBDIR ) ) {
			if ( nfiles == MAX_FOUND_FILES - 1 ) {
				break;
			}
			list[ nfiles ] = CopyString( findinfo.name );
			nfiles++;
		}
	} while ( _findnext (findhandle, &findinfo) != -1 );

	list[ nfiles ] = 0;

	_findclose (findhandle);

	// return a copy of the list
	*numfiles = nfiles;

	if ( !nfiles ) {
		return NULL;
	}

	listCopy = Z_Malloc( ( nfiles + 1 ) * sizeof( *listCopy ) );
	for ( i = 0 ; i < nfiles ; i++ ) {
		listCopy[i] = list[i];
	}
	listCopy[i] = NULL;

	return listCopy;
}

void	Sys_FreeFileList( char **list ) {
	int		i;

	if ( !list ) {
		return;
	}

	for ( i = 0 ; list[i] ; i++ ) {
		Z_Free( list[i] );
	}

	Z_Free( list );
}

char *Sys_GetInstallPath( void ) {
	static char	path[MAX_OSPATH];
	char		name[MAX_OSPATH];
	char		drive[4];
	DWORD		size;
	FILE		*f;
	int			i;

	path[0] = 0;
	size = sizeof( path );
	if ( LoadRegistryInfo( qfalse, "PATH", path, &size ) ) {
		Com_sprintf( name, sizeof( name ), "%s\\%s", path, "alice.exe" );
		f = fopen( name, "r" );
		if ( f ) {
			drive[0] = path[0];
			drive[1] = ':';
			drive[2] = '\\';
			drive[3] = 0;
			fclose( f );

			if ( GetDriveType( drive ) == DRIVE_CDROM ) {
				for ( i = 0; i < strlen( path ); i++ ) {
					if ( path[i] == '\\' ) {
						path[i] = '/';
					}
				}
				for ( i--; i > 0 && path[i] == '/'; i-- ) {
				}
				path[i + 1] = 0;

				return path;
			}
		}
		path[0] = 0;
	}

	return path;
}

qboolean Sys_HasInstallPath( void ) {
	char	*path;

	path = Sys_GetInstallPath();
	if ( path && path[0] ) {
		return qtrue;
	}
	return qfalse;
}

/*
================
Sys_GetClipboardData

================
*/
char *Sys_GetClipboardData( void ) {
	char *data = NULL;
	char *cliptext;

	if ( OpenClipboard( NULL ) != 0 ) {
		HANDLE hClipboardData;

		if ( ( hClipboardData = GetClipboardData( CF_TEXT ) ) != 0 ) {
			if ( ( cliptext = GlobalLock( hClipboardData ) ) != 0 ) {
				data = Z_Malloc( GlobalSize( hClipboardData ) + 1 );
				strcpy( data, cliptext );
				GlobalUnlock( hClipboardData );

				strtok( data, "\n\r\b" );
			}
		}
		CloseClipboard();
	}
	return data;
}

char *Sys_GetWholeClipboard( void ) {
	static char	buffer[4096];
	char		*cliptext;
	char		*out;
	HANDLE		hClipboardData;

	buffer[0] = 0;
	if ( OpenClipboard( NULL ) ) {
		if ( ( hClipboardData = GetClipboardData( CF_TEXT ) ) != 0 ) {
			if ( ( cliptext = GlobalLock( hClipboardData ) ) != 0 ) {
				if ( strlen( cliptext ) < sizeof( buffer ) ) {
					for ( out = buffer; *cliptext; cliptext++ ) {
						if ( *cliptext != '\r' ) {
							*out++ = *cliptext;
						}
					}
					*out = 0;
				}
				GlobalUnlock( hClipboardData );
			}
		}
		CloseClipboard();
	}
	return buffer;
}

void Sys_SetClipboard( const char *text ) {
	char	buffer[4096 + 4];
	char	*out;
	int		len;
	HGLOBAL	hMem;
	char	*mem;

	out = buffer;
	for ( len = 0; *text; text++ ) {
		if ( len >= 4096 ) {
			break;
		}
		if ( *text == '\n' ) {
			*out++ = '\r';
			len++;
		}
		*out++ = *text;
		len++;
	}
	if ( len == 4096 ) {
		return;
	}
	*out = 0;

	if ( OpenClipboard( NULL ) ) {
		hMem = GlobalAlloc( GMEM_MOVEABLE | GMEM_DDESHARE, strlen( buffer ) + 1 );
		if ( hMem ) {
			mem = GlobalLock( hMem );
			if ( mem ) {
				strcpy( mem, buffer );
				GlobalUnlock( hMem );
				EmptyClipboard();
				SetClipboardData( CF_TEXT, hMem );
			}
		}
		CloseClipboard();
		if ( hMem ) {
			GlobalFree( hMem );
		}
	}
}

static HINSTANCE	game_library;
static HINSTANCE	cgame_library;
static cvar_t		*gamedll;
static cvar_t		*cgamedll;

void Sys_UnloadGame( void ) {
	if ( game_library ) {
		if ( !FreeLibrary( game_library ) ) {
			Com_Error( ERR_FATAL, "FreeLibrary failed for game library" );
		}
		game_library = NULL;
	}
}

void *Sys_GetGameAPI( void *parms ) {
	void	*(*GetGameAPI) (void *);
	char	name[MAX_OSPATH];
	LPVOID	lpMsgBuf;

	if ( game_library ) {
		Com_Error( ERR_FATAL, "Sys_GetGameAPI without Sys_UnloadingGame" );
	}

	gamedll = Cvar_Get( "gamedll", "", 0 );
	if ( gamedll->string[0] ) {
		game_library = LoadLibrary( gamedll->string );
		if ( game_library ) {
			Com_DPrintf( "LoadLibrary (%s)\n", gamedll->string );
		} else {
			FormatMessage( FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, NULL, GetLastError(),
				MAKELANGID( LANG_NEUTRAL, SUBLANG_DEFAULT ), (LPTSTR)&lpMsgBuf, 0, NULL );
			Com_Printf( "LoadLibrary(\"%s\") failed\n", gamedll->string );
			Com_Printf( "...reason: '%s'\n", lpMsgBuf );
			Com_Error( ERR_FATAL, "Couldn't load game" );
			return NULL;
		}
	} else {
		game_library = LoadLibrary( "fgamex86.dll" );
		if ( !game_library ) {
			Com_sprintf( name, sizeof( name ), "%s/%s", FS_Gamedir(), "fgamex86.dll" );
			game_library = LoadLibrary( name );
		}
		if ( game_library ) {
			Com_DPrintf( "LoadLibrary (%s)\n", name );
		} else {
			FormatMessage( FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, NULL, GetLastError(),
				MAKELANGID( LANG_NEUTRAL, SUBLANG_DEFAULT ), (LPTSTR)&lpMsgBuf, 0, NULL );
			Com_Printf( "LoadLibrary(\"%s\") failed\n", name );
			Com_Printf( "...reason: '%s'\n", lpMsgBuf );
			Com_Error( ERR_FATAL, "Couldn't load game" );
		}
	}

	GetGameAPI = ( void *( * )( void * ) )GetProcAddress( game_library, "GetGameAPI" );
	if ( !GetGameAPI ) {
		Sys_UnloadGame();
		return NULL;
	}

	return GetGameAPI( parms );
}

void Sys_UnloadCGame( void ) {
	if ( cgame_library ) {
		if ( !FreeLibrary( cgame_library ) ) {
			Com_Error( ERR_FATAL, "FreeLibrary failed for cgame_library" );
		}
		cgame_library = NULL;
	}
}

void *Sys_GetCGameAPI( void ) {
	void	*(*GetCGameAPI) (void);
	char	name[MAX_OSPATH];

	Sys_UnloadCGame();

	Com_DPrintf( "LoadLibrary (%s)\n", "cgamex86.dll" );
	cgamedll = Cvar_Get( "cgamedll", "", 0 );
	if ( cgamedll->string[0] ) {
		cgame_library = LoadLibrary( cgamedll->string );
		if ( cgame_library ) {
			Com_DPrintf( "LoadLibrary (%s)\n", cgamedll->string );
		} else {
			LPVOID	lpMsgBuf;

			FormatMessage( FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, NULL, GetLastError(),
				MAKELANGID( LANG_NEUTRAL, SUBLANG_DEFAULT ), (LPTSTR)&lpMsgBuf, 0, NULL );
			Com_Printf( "LoadLibrary(\"%s\") failed\n", cgamedll->string );
			Com_Printf( "...reason: '%s'\n", lpMsgBuf );
			Com_Error( ERR_FATAL, "Couldn't load cgame" );
		}
	} else {
		cgame_library = LoadLibrary( "cgamex86.dll" );
		if ( !cgame_library ) {
			Com_sprintf( name, sizeof( name ), "%s/%s", FS_Gamedir(), "cgamex86.dll" );
			cgame_library = LoadLibrary( name );
			if ( !cgame_library ) {
				LPVOID	lpMsgBuf;

				FormatMessage( FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, NULL, GetLastError(),
					MAKELANGID( LANG_NEUTRAL, SUBLANG_DEFAULT ), (LPTSTR)&lpMsgBuf, 0, NULL );
				Com_Printf( "LoadLibrary(\"%s\") failed\n", "cgamex86.dll" );
				Com_Printf( "...reason: '%s'\n", lpMsgBuf );
				Com_Error( ERR_FATAL, "Couldn't load cgame" );
			}
		}
	}

	GetCGameAPI = ( void *( * )( void ) )GetProcAddress( cgame_library, "GetCGameAPI" );
	if ( !GetCGameAPI ) {
		Com_Error( ERR_FATAL, "GetProcAddress failed on GetCGameAPI" );
	}

	return GetCGameAPI();
}

/*
========================================================================

BACKGROUND FILE STREAMING

========================================================================
*/

/*
===============
Sys_InitStreamThread

================
*/
void Sys_InitStreamThread( void ) {
}

/*
===============
Sys_ShutdownStreamThread

================
*/
void Sys_ShutdownStreamThread( void ) {
}

/*
===============
Sys_BeginStreamedFile

================
*/
void Sys_BeginStreamedFile( fileHandle_t f, int readAhead ) {
}

/*
===============
Sys_EndStreamedFile

================
*/
void Sys_EndStreamedFile( fileHandle_t f ) {
}

/*
===============
Sys_StreamedRead

================
*/
int Sys_StreamedRead( void *buffer, int size, int count, fileHandle_t f ) {
   return FS_Read( buffer, size * count, f );
}

/*
===============
Sys_StreamSeek

================
*/
void Sys_StreamSeek( fileHandle_t f, int offset, int origin ) {
   FS_Seek( f, offset, origin );
}

/*
========================================================================

EVENT LOOP

========================================================================
*/

#define	MAX_QUED_EVENTS		256
#define	MASK_QUED_EVENTS	( MAX_QUED_EVENTS - 1 )

sysEvent_t	eventQue[MAX_QUED_EVENTS];
int			eventHead, eventTail;
byte		sys_packetReceived[MAX_MSGLEN];

/*
================
Sys_QueEvent

A time of 0 will get the current time
Ptr should either be null, or point to a block of data that can
be freed by the game later.
================
*/
void Sys_QueEvent( int time, sysEventType_t type, int value, int value2, int ptrLength, void *ptr ) {
	sysEvent_t	*ev;

	ev = &eventQue[ eventHead & MASK_QUED_EVENTS ];
	if ( eventHead - eventTail >= MAX_QUED_EVENTS ) {
		Com_Printf("Sys_QueEvent: overflow\n");
		// we are discarding an event, but don't leak memory
		if ( ev->evPtr ) {
			Z_Free( ev->evPtr );
		}
		eventTail++;
	}

	eventHead++;

	if ( time == 0 ) {
		time = Sys_Milliseconds();
	}

	ev->evTime = time;
	ev->evType = type;
	ev->evValue = value;
	ev->evValue2 = value2;
	ev->evPtrLength = ptrLength;
	ev->evPtr = ptr;
}

/*
================
Sys_GetEvent

================
*/
sysEvent_t Sys_GetEvent( void ) {
    MSG			msg;
	sysEvent_t	ev;
	char		*s;
	msg_t		netmsg;
	netadr_t	adr;

	// return if we have data
	if ( eventHead > eventTail ) {
		eventTail++;
		return eventQue[ ( eventTail - 1 ) & MASK_QUED_EVENTS ];
	}

	// pump the message loop
	while (PeekMessage (&msg, NULL, 0, 0, PM_NOREMOVE)) {
		if ( !GetMessage (&msg, NULL, 0, 0) ) {
			Com_Quit_f();
		}

		// save the msg time, because wndprocs don't have access to the timestamp
		g_wv.sysMsgTime = msg.time;

		if ( msg.message != WM_KEYDOWN || ( ( msg.lParam >> 16 ) & 0xff ) != 0x29 ) {
			TranslateMessage (&msg);
		}
      	DispatchMessage (&msg);
	}

	// check for console commands
	s = Sys_ConsoleInput();
	if ( s ) {
		char	*b;
		int		len;

		len = strlen( s ) + 1;
		b = Z_Malloc( len );
		strcpy( b, s );
		Sys_QueEvent( 0, SE_CONSOLE, 0, 0, len, b );
	}

	// check for network packets
	MSG_Init( &netmsg, sys_packetReceived, sizeof( sys_packetReceived ) );
	if ( Sys_GetPacket ( &adr, &netmsg ) ) {
		netadr_t		*buf;
		int				len;

		// copy out to a seperate buffer for qeueing
		// the readcount stepahead is for SOCKS support
		len = sizeof( netadr_t ) + netmsg.cursize - netmsg.readcount;
		buf = Z_Malloc( len );
		*buf = adr;
		memcpy( buf+1, &netmsg.data[netmsg.readcount], netmsg.cursize - netmsg.readcount );
		Sys_QueEvent( 0, SE_PACKET, 0, 0, len, buf );
	}

	// return if we have data
	if ( eventHead > eventTail ) {
		eventTail++;
		return eventQue[ ( eventTail - 1 ) & MASK_QUED_EVENTS ];
	}

	// create an empty event to return

	memset( &ev, 0, sizeof( ev ) );
	ev.evTime = timeGetTime();

	return ev;
}

//================================================================

void *Sys_HeapCreate( int size ) {
	return HeapCreate( 0, size, 0 );
}

void Sys_HeapDestroy( void *heap ) {
	HeapDestroy( heap );
}

void *Sys_HeapAlloc( void *heap, int size ) {
	return HeapAlloc( heap, 0, size );
}

void Sys_HeapFree( void *heap, void *ptr ) {
	HeapFree( heap, 0, ptr );
}

int Sys_HeapCheck( void *heap ) {
	return HeapValidate( heap, 0, NULL );
}

/*
=================
Sys_In_Restart_f

Restart the input subsystem
=================
*/
void Sys_In_Restart_f( void ) {
	IN_Shutdown();
	IN_Init();
}

/*
=================
Sys_Net_Restart_f

Restart the network subsystem
=================
*/
void Sys_Net_Restart_f( void ) {
	NET_Restart();
}

/*
================
Sys_Init

Called after the common systems (cvars, files, etc)
are initialized
================
*/
#define OSR2_BUILD_NUMBER 1111
#define WIN98_BUILD_NUMBER 1998

void Sys_Init( void ) {
	int cpuid;

	// make sure the timer is high precision, otherwise
	// NT gets 18ms resolution
	timeBeginPeriod( 1 );

	Cmd_AddCommand ("in_restart", Sys_In_Restart_f);
	Cmd_AddCommand ("net_restart", Sys_Net_Restart_f);

	g_wv.osversion.dwOSVersionInfoSize = sizeof( g_wv.osversion );

	if (!GetVersionEx (&g_wv.osversion))
		Sys_Error ("Couldn't get OS info");

	if (g_wv.osversion.dwMajorVersion < 4)
		Sys_Error ("Quake3 requires Windows version 4 or greater");
	if (g_wv.osversion.dwPlatformId == VER_PLATFORM_WIN32s)
		Sys_Error ("Quake3 doesn't run on Win32s");

	Cvar_Set( "arch_major_version", va( "%d", g_wv.osversion.dwMajorVersion ) );
	Cvar_Set( "arch_minor_version", va( "%d", g_wv.osversion.dwMinorVersion ) );

	if ( g_wv.osversion.dwPlatformId == VER_PLATFORM_WIN32_NT )
	{
		Cvar_Set( "arch", "winnt" );
	}
	else if ( g_wv.osversion.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS )
	{
		if ( LOWORD( g_wv.osversion.dwBuildNumber ) >= WIN98_BUILD_NUMBER )
		{
			Cvar_Set( "arch", "win98" );
		}
		else if ( LOWORD( g_wv.osversion.dwBuildNumber ) >= OSR2_BUILD_NUMBER )
		{
			Cvar_Set( "arch", "win95 osr2.x" );
		}
		else
		{
			Cvar_Set( "arch", "win95" );
		}
	}
	else
	{
		Cvar_Set( "arch", "unknown Windows variant" );
	}

	// save out a couple things in rom cvars for the renderer to access
	Cvar_Get( "win_hinstance", va("%i", (int)g_wv.hInstance), CVAR_ROM );
	Cvar_Get( "win_wndproc", va("%i", (int)MainWndProc), CVAR_ROM );

	//
	// figure out our CPU
	//
	Cvar_Get( "sys_cpustring", "detect", 0 );
	if ( !Q_stricmp( Cvar_VariableString( "sys_cpustring"), "detect" ) )
	{
		Com_Printf( "...detecting CPU, found " );

		cpuid = Sys_GetProcessorId();

		switch ( cpuid )
		{
		case CPUID_GENERIC:
			Cvar_Set( "sys_cpustring", "generic" );
			break;
		case CPUID_INTEL_UNSUPPORTED:
			Cvar_Set( "sys_cpustring", "x86 (pre-Pentium)" );
			break;
		case CPUID_INTEL_PENTIUM:
			Cvar_Set( "sys_cpustring", "x86 (P5/PPro, non-MMX)" );
			break;
		case CPUID_INTEL_MMX:
			Cvar_Set( "sys_cpustring", "x86 (P5/Pentium2, MMX)" );
			break;
		case CPUID_INTEL_KATMAI:
			Cvar_Set( "sys_cpustring", "Intel Pentium III" );
			break;
		case CPUID_AMD_3DNOW:
			Cvar_Set( "sys_cpustring", "AMD w/ 3DNow!" );
			break;
		case CPUID_AXP:
			Cvar_Set( "sys_cpustring", "Alpha AXP" );
			break;
		default:
			Com_Error( ERR_FATAL, "Unknown cpu type %d\n", cpuid );
			break;
		}
	}
	else
	{
		Com_Printf( "...forcing CPU type to " );
		if ( !Q_stricmp( Cvar_VariableString( "sys_cpustring" ), "generic" ) )
		{
			cpuid = CPUID_GENERIC;
		}
		else if ( !Q_stricmp( Cvar_VariableString( "sys_cpustring" ), "x87" ) )
		{
			cpuid = CPUID_INTEL_PENTIUM;
		}
		else if ( !Q_stricmp( Cvar_VariableString( "sys_cpustring" ), "mmx" ) )
		{
			cpuid = CPUID_INTEL_MMX;
		}
		else if ( !Q_stricmp( Cvar_VariableString( "sys_cpustring" ), "3dnow" ) )
		{
			cpuid = CPUID_AMD_3DNOW;
		}
		else if ( !Q_stricmp( Cvar_VariableString( "sys_cpustring" ), "PentiumIII" ) )
		{
			cpuid = CPUID_INTEL_KATMAI;
		}
		else if ( !Q_stricmp( Cvar_VariableString( "sys_cpustring" ), "axp" ) )
		{
			cpuid = CPUID_AXP;
		}
		else
		{
			Com_Printf( "WARNING: unknown sys_cpustring '%s'\n", Cvar_VariableString( "sys_cpustring" ) );
			cpuid = CPUID_GENERIC;
		}
	}
	Cvar_SetValue( "sys_cpuid", cpuid );
	Com_Printf( "%s\n", Cvar_VariableString( "sys_cpustring" ) );

	Cvar_Set( "username", Sys_GetCurrentUser() );

	IN_Init();		// FIXME: not in dedicated?
}

void Sys_SaveMemoryFile( const char *name, const void *buffer, int length ) {
}

void Sys_SaveConfigFile( const void *buffer, int length ) {
}

int Sys_IsSignedIn( void ) {
	return 0;
}

int Sys_IsStorageReady( void ) {
	return 0;
}

int Sys_IsOnline( void ) {
	return 0;
}

void Sys_ShowSignIn( void ) {
}

void Sys_UnlockAchievement( int achievement ) {
}

void Sys_ShowAchievements( void ) {
}

int Sys_GetAchievementCount( void ) {
	return 0;
}

//=======================================================================

int			totalMsec, countMsec;

/*
==================
WinMain

==================
*/
int WINAPI WinMain (HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	char		cwd[MAX_OSPATH];
	char		moduleName[300];
	int			startTime, endTime;

    // should never get a previous instance in Win32
    if ( hPrevInstance ) {
        return 0;
	}

	if ( !FindWindowEx( NULL, NULL, "American McGee's AliceWin", NULL ) && !FindWindowEx( NULL, NULL, "American McGee's AliceConsole", NULL ) ) {
		GetModuleFileName( NULL, moduleName, sizeof( moduleName ) );
		if ( !stricmp( moduleName, "m:\\alice\\_alice.exe" ) || !stricmp( moduleName, "\\\\magic8ball\\M:\\alice\\_alice.exe" ) ) {
			MessageBox( NULL, "You should be running alice.bat, not _alice.exe.  Ask any of the programmers if you don't know how or why to do this.\n\nI'm going to exit now.  Bye.", "Error.", MB_OK );
			ExitProcess( 1 );
		}

		g_wv.hInstance = hInstance;
		Q_strncpyz( sys_cmdline, lpCmdLine, sizeof( sys_cmdline ) );
		Loc_Init();

		if ( strstr( sys_cmdline, "-FRA" ) ) {
			g_eLanguage = LANGUAGE_FRENCH;
		} else if ( strstr( sys_cmdline, "-ESN" ) ) {
			g_eLanguage = LANGUAGE_SPANISH;
		} else if ( strstr( sys_cmdline, "-DEU" ) ) {
			g_eLanguage = LANGUAGE_GERMAN;
		}

		//if ( !strstr( sys_cmdline, "-RunningFromAlice2" ) ) {
		//	ExitProcess( 1 );
		//}

		// done before Com/Sys_Init since we need this for error output
		Sys_CreateConsole();

		// no abort/retry/fail errors
		SetErrorMode( SEM_FAILCRITICALERRORS );

		// get the initial time base
		Sys_Milliseconds();

		Com_Init( sys_cmdline );
		NET_Init();
		S_Init( qtrue );

		_getcwd (cwd, sizeof(cwd));
		Com_Printf("Working directory: %s\n", cwd);

		// hide the early console since we've reached the point where we
		// have a working graphics subsystems
		if ( !com_dedicated->integer && !com_viewlog->integer ) {
			Sys_ShowConsole( 0, qfalse );
		}

		// main game loop
		while( 1 ) {
			// if not running as a game client, sleep a bit
			if ( IsIconic( g_wv.hWnd ) ) {
				Sleep( 50 );
			} else if ( com_dedicated && com_dedicated->integer ) {
				Sleep( 5 );
			}

			_controlfp( ( unsigned )-1, _MCW_EM );

			startTime = Sys_Milliseconds();

			// run the game
			Com_Frame();

			endTime = Sys_Milliseconds();
			totalMsec += endTime - startTime;
			countMsec++;
		}

		// never gets here
	}

	MessageBox( NULL, "An instance of Alice is already running on this machine.\nThis instance will now exit.", "American McGee's Alice", MB_ICONHAND );
	return 0;
}

