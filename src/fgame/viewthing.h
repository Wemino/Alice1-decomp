//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Actor code for the viewthing.
//

#ifndef __VIEWTHING_H__
#define __VIEWTHING_H__

#include "animate.h"

class ViewMaster : public Listener {
public:
	EntityPtr current_viewthing;

	CLASS_PROTOTYPE( ViewMaster );

	ViewMaster();
	void Init( void );
	void Next( Event *ev );
	void Prev( Event *ev );
	void DeleteAll( Event *ev );
	void Spawn( Event *ev );
	void SetModelEvent( Event *ev );
	void PassEvent( Event *ev );

	virtual void Archive( Archiver &arc );
};

inline void ViewMaster::Archive( Archiver &arc ) {
	Listener::Archive( arc );

	arc.ArchiveSafePointer( &current_viewthing );
}

extern ViewMaster Viewmodel;

class Viewthing : public Animate {
public:
	int    animstate;
	int    frame;
	int    lastframe;
	Vector baseorigin;
	byte   origSurfaces[MAX_MODEL_SURFACES];

	Viewthing();
	CLASS_PROTOTYPE( Viewthing );

	void UpdateCvars( qboolean quiet = qfalse );
	void PrintTime( Event *ev );
	void ThinkEvent( Event *ev );
	void LastFrameEvent( Event *ev );
	void ToggleAnimateEvent( Event *ev );
	void ToggleShadowEvent( Event *ev );
	void SetModelEvent( Event *ev );
	void NextFrameEvent( Event *ev );
	void PrevFrameEvent( Event *ev );
	void NextAnimEvent( Event *ev );
	void PrevAnimEvent( Event *ev );
	void ScaleUpEvent( Event *ev );
	void ScaleDownEvent( Event *ev );
	void SetScaleEvent( Event *ev );
	void SetYawEvent( Event *ev );
	void SetPitchEvent( Event *ev );
	void SetRollEvent( Event *ev );
	void SetAnglesEvent( Event *ev );
	void AttachModel( Event *ev );
	void Delete( Event *ev );
	void DetachAll( Event *ev );
	void ChangeOrigin( Event *ev );
	void SaveSurfaces( Event *ev );
	void SetAnim( Event *ev );

	virtual void Archive( Archiver &arc );
};

inline void Viewthing::Archive( Archiver &arc ) {
	Animate::Archive( arc );

	arc.ArchiveInteger( &animstate );
	arc.ArchiveInteger( &frame );
	arc.ArchiveInteger( &lastframe );
	arc.ArchiveVector( &baseorigin );
	arc.ArchiveRaw( origSurfaces, sizeof( origSurfaces ) );
}

#endif /* viewthing.h */
