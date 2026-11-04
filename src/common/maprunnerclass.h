#ifndef __MAPRUNNERCLASS_H__
#define __MAPRUNNERCLASS_H__

#include "filepickerclass.h"

class MapRunnerClass : public FilePickerClass {
public:
	CLASS_PROTOTYPE( MapRunnerClass );

	virtual void FileChosen( str &currentDirectory, str &partialName, str &fullname );
};

class ViewSpawnerClass : public FilePickerClass {
public:
	CLASS_PROTOTYPE( ViewSpawnerClass );

	virtual void FileChosen( str &currentDirectory, str &partialName, str &fullname );
};

#endif
