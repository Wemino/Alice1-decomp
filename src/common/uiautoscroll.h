#ifndef __UIAUTOSCROLL_H__
#define __UIAUTOSCROLL_H__

#include "uiwidget.h"

class AutoScrollImage {
public:
	UIReggedMaterial *m_material;
	str               m_shaderName;
	float             m_line;
	float             m_x;
	float             m_width;
	float             m_height;
	bool              m_fade;
};

class UIAutoScroll : public UIWidget {
public:
	UIAutoScroll();
	CLASS_PROTOTYPE( UIAutoScroll );

	virtual void Draw( void );

	Container<str>             m_lines;
	Container<AutoScrollImage> m_images;
	float                      m_scrollOffset;
	float                      m_scrollSpeed;

	void LoadFileEvent( Event *ev );
	void ClearListEvent( Event *ev );
	void AddLineEvent( Event *ev );
	void AddImageEvent( Event *ev );
	void ResetScroll( Event *ev );
	void ScrollSpeedEvent( Event *ev );
};

#endif
