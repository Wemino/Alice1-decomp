//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Animate class
//

#ifndef __ANIMATE_H__
#define __ANIMATE_H__

#include "g_local.h"
#include "bg_public.h"
#include "entity.h"
#include "level.h"

extern Event EV_StopAnimating;
extern Event EV_EndDeadTime_Legs;
extern Event EV_EndDeadTime_Torso;

#define MINIMUM_DELTA_MOVEMENT 1
#define MINIMUM_DELTA_MOVEMENT_PER_FRAME ( MINIMUM_DELTA_MOVEMENT / 20.0f )

class Animate;

typedef SafePtr<Animate> AnimatePtr;

class Animate : public Entity {
private:
	Event *animDoneEvent;
	Event *torso_animDoneEvent;

	float legs_animtime;
	float torso_animtime;

	float legs_starttime;
	float torso_starttime;

	float legs_frametime;
	float torso_frametime;

	int legs_numframes;
	int torso_numframes;

	str currentAnim;

	void FrameDeltaEvent( Event *ev );
	void EndAnim( bodypart_t part );
	void Legs_AnimDoneEvent( Event *ev );
	void Legs_AnimEvent( Event *ev );
	void Legs_SetFrameEvent( Event *ev );
	void Legs_StopAnimating( Event *ev );
	void Torso_AnimDoneEvent( Event *ev );
	void Torso_AnimEvent( Event *ev );
	void Torso_SetFrameEvent( Event *ev );
	void Torso_StopAnimating( Event *ev );
	void NewAnimEvent( Event *ev );

public:
	// Animation variables
	Vector frame_delta; // current movement from this frame
	Animate();
	CLASS_PROTOTYPE( Animate );

	void         RandomAnimate( const char *animname, Event *endevent = NULL, bodypart_t part = legs );
	void         RandomAnimate( const char *animname, Event &endevent, bodypart_t part = legs );
	void         NewAnim( int animnum, bodypart_t part = legs );
	const char  *AnimName( bodypart_t part = legs );
	void         ClearLegsAnim( void );
	void         ClearTorsoAnim( void );
	void         SetAnimDoneEvent( Event &event, bodypart_t part = legs );
	qboolean     HasAnim( const char *animname );
	virtual void Archive( Archiver &arc );
	void         EndDeadTime_Legs( Event *ev );
	void         EndDeadTime_Torso( Event *ev );
	virtual void StopAnimating( bodypart_t part = legs );
	virtual void StopAnimatingAtEnd( bodypart_t part = legs );
	void         SetFrame( int framenum, bodypart_t part = legs, int anim = -1 );
	void         NewAnim( int animnum, Event &endevent, bodypart_t part = legs );
	void         NewAnim( int animnum, Event *endevent, bodypart_t part = legs );
	void         SetAnimDoneEvent( Event *event, bodypart_t part = legs );
	virtual int  CurrentAnim( bodypart_t part = legs );
	virtual int  CurrentFrame( bodypart_t part = legs );
	int          NumAnims( void );
	int          NumFrames( bodypart_t part = legs );
	float        AnimTime( bodypart_t part = legs );
};

inline void Animate::RandomAnimate( const char *animname, Event &endevent, bodypart_t part ) {
	Event *ev;

	ev = new Event( endevent );
	RandomAnimate( animname, ev, part );
}

inline int Animate::CurrentAnim( bodypart_t part ) {
	switch ( part ) {
	case legs:
		return edict->s.anim & ANIM_MASK;
		break;
	case torso:
		return edict->s.torso_anim & ANIM_MASK;
		break;
	default:
		warning( "CurrentAnim", "Unknown body part %d", part );
		return -1;
		break;
	}
}

inline int Animate::CurrentFrame( bodypart_t part ) {
	int frame;

	switch ( part ) {
	case legs:
		if ( edict->s.frame & FRAME_EXPLICIT ) {
			frame = edict->s.frame & FRAME_MASK;
		} else {
			if ( legs_numframes ) {
				frame = (int)( (float)( ( level.time - legs_starttime ) * legs_numframes ) / legs_animtime + 0.5f );
				while ( frame >= legs_numframes )
					frame -= legs_numframes;
			} else {
				frame = 0;
			}
		}
		break;
	case torso:
		if ( edict->s.torso_frame & FRAME_EXPLICIT ) {
			frame = edict->s.torso_frame & FRAME_MASK;
		} else {
			if ( torso_numframes ) {
				frame = (int)( (float)( ( level.time - torso_starttime ) * torso_numframes ) / torso_animtime + 0.5f );
				while ( frame >= torso_numframes )
					frame -= torso_numframes;
			} else {
				frame = 0;
			}
		}
		break;
	default:
		warning( "CurrentFrame", "Unknown body part %d", part );
		frame = 0;
		break;
	}
	return frame;
}

inline int Animate::NumFrames( bodypart_t part ) {
	switch ( part ) {
	case legs:
		return legs_numframes;
		break;
	case torso:
		return torso_numframes;
		break;
	default:
		warning( "NumFrames", "Unknown body part %d", part );
		return 0;
		break;
	}
}

inline float Animate::AnimTime( bodypart_t part ) {
	switch ( part ) {
	case legs:
		return legs_animtime;
		break;
	case torso:
		return torso_animtime;
		break;
	default:
		warning( "AnimTime", "Unknown body part %d", part );
		return 0;
		break;
	}
}

inline int Animate::NumAnims( void ) {
	return gi.NumAnims( edict->s.modelindex );
}

inline const char *Animate::AnimName( bodypart_t part ) {
	switch ( part ) {
	case legs:
		return gi.Anim_NameForNum( edict->s.modelindex, CurrentAnim( part ) );
		break;
	case torso:
		return gi.Anim_NameForNum( edict->s.modelindex, CurrentAnim( part ) );
		break;
	default:
		warning( "AnimName", "Unknown body part %d", part );
		return NULL;
		break;
	}
}

inline void Animate::Archive( Archiver &arc ) {
	Entity::Archive( arc );

	arc.ArchiveVector( &frame_delta );
	arc.ArchiveEventPointer( &animDoneEvent );
	arc.ArchiveEventPointer( &torso_animDoneEvent );
	arc.ArchiveFloat( &legs_animtime );
	arc.ArchiveFloat( &torso_animtime );
	arc.ArchiveFloat( &legs_starttime );
	arc.ArchiveFloat( &torso_starttime );
	arc.ArchiveFloat( &legs_frametime );
	arc.ArchiveFloat( &torso_frametime );
	arc.ArchiveInteger( &legs_numframes );
	arc.ArchiveInteger( &torso_numframes );
	arc.ArchiveString( &currentAnim );
}

#endif /* animate.h */
