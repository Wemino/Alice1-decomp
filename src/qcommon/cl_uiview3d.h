#ifndef __CL_UIVIEW3D_H__
#define __CL_UIVIEW3D_H__

#include "uiwidget.h"

class View3D : public UIWidget {
protected:
	float             m_printfadetime;
	float             m_printalpha;
	str               m_printstring;
	UIReggedMaterial *m_print_mat;
	UIReggedMaterial *m_fade_mat;
	int               m_locationprint;
	int               m_x_coord;
	int               m_y_coord;
	int               m_print_width;
	int               m_print_height;

public:
	qboolean m_letterboxactive;

	View3D();
	CLASS_PROTOTYPE( View3D );

	virtual void FrameInitialized( void );
	virtual void Draw( void );
	qboolean     LetterboxActive( void ) { return m_letterboxactive; }
	void         DrawLetterbox( void );
	void         DrawFades( void );
	void         Draw2D( void );
	void         DrawFPS( void );
	void         CenterPrint( void );
	void         LocationPrint( void );
	void         OnActivate( Event *ev );
	virtual void Pressed( Event *ev );
	void         UpdateCenterPrint( const char *s, float alpha );
	void         UpdateLocationPrint( int x, int y, const char *s, float alpha, int width, int height );
	void         ClearPrint( void );
	void         OnDeactivate( Event *ev );
};

#endif
