#ifndef __LEVELMARKS_H__
#define __LEVELMARKS_H__

#include "entity.h"

class Levelmarks : public Entity {
protected:
	float mark_width;
	str   mark_orientation;
	str   mark_shader;

public:
	Levelmarks();
	void         GetOrientation( Event *ev );
	void         GetDecalName( Event *ev );
	void         GetWidth( Event *ev );
	void         MarkSetup( Event *ev );
	virtual void Archive( Archiver &arc );
	CLASS_PROTOTYPE( Levelmarks );
};

inline void Levelmarks::Archive( Archiver &arc ) {
	Entity::Archive( arc );

	arc.ArchiveFloat( &mark_width );
	arc.ArchiveString( &mark_orientation );
	arc.ArchiveString( &mark_shader );
}

#endif
