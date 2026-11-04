#ifndef __UI_INIT_H__
#define __UI_INIT_H__

typedef struct cvar_s cvar_t;

int         UI_GetCvarInt( const char *name, int def );
void        UI_SetCvarInt( const char *name, int value );
const char *UI_GetCvarString( const char *name, const char *defval );
cvar_t     *UI_FindCvar( const char *name );
float       UI_GetCvarFloat( const char *name, float def );
void        UI_SetCvarFloat( const char *name, float value );

#endif
