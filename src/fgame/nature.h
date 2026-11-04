#ifndef __NATURE_H__
#define __NATURE_H__

#include "animate.h"

class Emitter : public Entity {
private:
	str  emitterName;
	void setEmitter( str name );
	void EmitterName( Event *ev );
public:
	CLASS_PROTOTYPE( Emitter );
	Emitter();
	virtual void Archive( Archiver &arc );
};

inline void Emitter::Archive( Archiver &arc ) {
	Entity::Archive( arc );

	arc.ArchiveString( &emitterName );
	if ( arc.Loading() ) {
		setEmitter( emitterName );
	}
}

class Rain : public Emitter {
private:
	str  rainName;
	void setRainName( str name );
public:
	Rain();
	CLASS_PROTOTYPE( Rain );
	virtual void Archive( Archiver &arc );
};

inline void Rain::Archive( Archiver &arc ) {
	Entity::Archive( arc );

	arc.ArchiveString( &rainName );
	if ( arc.Loading() ) {
		setRainName( rainName );
	}
}

class PuffDaddy : public Animate {
private:
	void Touch( Event *ev );
	void Idle( Event *ev );

public:
	PuffDaddy();
	CLASS_PROTOTYPE( PuffDaddy );
};

#endif
