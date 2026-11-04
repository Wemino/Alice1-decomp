#ifndef __MAGMAMAN_H__
#define __MAGMAMAN_H__

#include "actor.h"

class MagmaMan : public Actor {
protected:
	int      max_lava_armor;
	int      lava_armor;
	qboolean in_lava;
	float    lava_time;

public:
	MagmaMan();
	~MagmaMan();

	CLASS_PROTOTYPE( MagmaMan );

	virtual void Postthink( void );
	virtual void ArmorDamage( Event *ev );
	virtual void Archive( Archiver &arc );
};

#endif
