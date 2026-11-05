// win_local.h: Win32-specific Quake3 header file

#ifndef __WIN_LOCAL_H__
#define __WIN_LOCAL_H__

void	IN_MouseEvent( int mstate );
void	IN_RawMouseEvent( HRAWINPUT hRawInput );

void	Sys_QueEvent( int time, sysEventType_t type, int value, int value2, int ptrLength, void *ptr );

void	Sys_CreateConsole( void );
void	Sys_DestroyConsole( void );

char	*Sys_ConsoleInput( void );

qboolean	Sys_GetPacket( netadr_t *net_from, msg_t *net_message );

// Input subsystem

void	IN_Init( void );
void	IN_Shutdown( void );

void	IN_DeactivateWin32Mouse( void );
void	IN_ChangeResolution( void );

void	IN_Activate( qboolean active );
void	IN_Frame( void );

// window procedure
LONG WINAPI	MainWndProc( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam );

void	Conbuf_AppendText( const char *msg );

void	S_MILES_Activate( int value );

void	GLimp_Activate( qboolean active );

typedef struct
{
	
	HINSTANCE		reflib_library;		// Handle to refresh DLL 
	qboolean		reflib_active;

	HWND			hWnd;
	HINSTANCE		hInstance;
	qboolean		activeApp;
	qboolean		isMinimized;
	OSVERSIONINFO	osversion;

	// when we get a windows message, we store the time off so keyboard processing
	// can know the exact time of an event
	unsigned		sysMsgTime;
} WinVars_t;

extern WinVars_t	g_wv;

#endif
