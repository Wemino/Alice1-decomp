#ifndef __UIPICKFILECLASS_H__
#define __UIPICKFILECLASS_H__

#include "filepickerclass.h"

class UIPickFileClass : public FilePickerClass {
protected:
	Listener *m_retObj;
	Event    *m_retEvent;

	friend void PickFile( const char *filename, Listener *listener, Event *ev );

public:
	CLASS_PROTOTYPE( UIPickFileClass );

	virtual ~UIPickFileClass();
	virtual void FileChosen( str &currentDirectory, str &partialName, str &fullname );
};

#endif
