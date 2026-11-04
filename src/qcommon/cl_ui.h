#ifndef __CL_UI_H__
#define __CL_UI_H__

#include "q_shared.h"

extern cvar_t *ui_skipDepthClear;
extern cvar_t *ui_letterbox;

extern "C" float UI_GetWidthScale( void );
extern "C" float UI_GetHeightScale( void );
extern "C" float UI_GetWidthOffset( void );

void UI_FocusMenuIfExists( void );

const char *Loc_GetString( unsigned int index );
int         CL_Draw3DModel( float x, float y, float w, float h, int hmodel, float *const origin, float *offset, float *delta, float *angles, const char *animname, int frame, float *lightoffset, float *lightcolor, float intensity, float scale, float fov );
qboolean    UI_CloseInventory( void );
void        UI_DoInventory_f( void );
void        UI_WarpInventory( void );
void        UI_NextInventory( void );
void        UI_PrevInventory( void );
void        UI_DrawPillarboxes( void );
void        UI_InitExports( void );
void        UI_LoadTransTable( const char *filename );

#endif
