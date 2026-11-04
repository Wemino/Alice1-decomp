#ifndef __SOUNDPICKERCLASS_H__
#define __SOUNDPICKERCLASS_H__

#include "filepickerclass.h"

class SoundPickerClass : public FilePickerClass {
public:
	SoundPickerClass();
	CLASS_PROTOTYPE( SoundPickerClass );

	virtual void FileSelected( str &currentDirectory, str &partialName, str &fullname );
	virtual void FileChosen( str &currentDirectory, str &partialName, str &fullname );
};

#endif
