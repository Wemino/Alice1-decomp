#ifndef __UISLIDER_H__
#define __UISLIDER_H__

#include "uiwidget.h"

#define SLIDER_FLOAT	0
#define SLIDER_INTEGER	1

class UISlider : public UIWidget {
protected:
	bool              m_initialized;
	float             m_minValue;
	float             m_maxValue;
	int               m_trackLeft;
	int               m_trackRight;
	int               m_arrowWidth;
	float             m_value;
	float             m_oldValue;
	float             m_thumbWidth;
	UIRect2D          m_sliderRegion;
	UIRect2D          m_prevRegion;
	UIRect2D          m_nextRegion;
	int               m_sliderType;
	float             m_stepSize;
	bool              m_prevPressed;
	bool              m_nextPressed;
	bool              m_thumbDragging;
	int               reserved;
	UIReggedMaterial *m_prevMaterial;
	UIReggedMaterial *m_nextMaterial;
	UIReggedMaterial *m_thumbMaterial;
	UIReggedMaterial *m_prevPressedMaterial;
	UIReggedMaterial *m_nextPressedMaterial;
	UIReggedMaterial *m_thumbPressedMaterial;
	UIReggedMaterial *m_barMaterial;

public:
	CLASS_PROTOTYPE( UISlider );

	virtual void Draw( void );
	virtual void FrameInitialized( void );
	virtual int  KeyEvent( int key, int time );
	virtual void UpdateData( void );
	virtual void UpdateUIElement( void );

	void setStep( float value ) { m_stepSize = value; }
	void setType( int type );
	void setRange( float min, float max );
	void Increment( void );
	void Decrement( void );
	void MouseDragged( Event *ev );
	void LayoutSetRange( Event *ev );
	void LayoutSetStep( Event *ev );
	void LayoutSetType( Event *ev );
	void LayoutSliderThumbShader( Event *ev );
	void LayoutSliderLeftShader( Event *ev );
	void LayoutSliderRightShader( Event *ev );
	void MouseExited( Event *ev );
	void Pressed( Event *ev );
	void AutoIncrement( Event *ev );
	void AutoDecrement( Event *ev );
	void MouseEntered( Event *ev );
	void Released( Event *ev );

	UISlider();
};

#endif
