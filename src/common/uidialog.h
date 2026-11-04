#ifndef __UIDIALOG_H__
#define __UIDIALOG_H__

#include "uifloatingwindow.h"

class UILabel;

class UIDialog : public UIFloatingWindow {
protected:
	UILabel  *m_label;
	UIWidget *m_okButton;
	UIWidget *m_cancelButton;

public:
	UIDialog();
	virtual ~UIDialog();
	virtual void FrameInitialized( void );
	virtual void LinkCvar( str cvarname );
	void         SetOKCommand( str command );
	void         SetLabelMaterial( UIReggedMaterial *mat );
	void         SetOkMaterial( UIReggedMaterial *mat );
	void         SetCancelMaterial( UIReggedMaterial *mat );
};

#endif
