//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
//

#ifndef __PATH_H__
#define __PATH_H__

#include "class.h"
#include "container.h"
#include "navigate.h"

class Path : public Class {
private:
	Container<PathNodePtr> pathlist;
	Container<float>       distanceToNextNode;
	Container<Vector>      dirToNextNode;
	float                  pathlength;
	PathNodePtr            from;
	PathNodePtr            to;
	int                    nextnode;

public:
	CLASS_PROTOTYPE( Path );

	Path();
	Path( int numnodes );
	void         Clear( void );
	void         Reset( void );
	void         AddNode( PathNode *node );
	PathNode    *GetNode( int num );
	PathNode    *NextNode( void );
	PathNode    *NextNode( PathNode *node );
	Vector       ClosestPointOnPath( Vector pos );
	float        DistanceAlongPath( Vector pos );
	Vector       PointAtDistance( float dist );
	PathNode    *NextNode( float dist );
	void         DrawPath( float r, float g, float b, float time );
	int          NumNodes( void );
	float        Length( void );
	PathNode    *Start( void );
	PathNode    *End( void );
	virtual void Archive( Archiver &arc );
};

inline void Path::Archive( Archiver &arc ) {
	PathNodePtr node;
	int         i, num;

	Class::Archive( arc );

	if ( arc.Saving() ) {
		num = pathlist.NumObjects();
	}
	arc.ArchiveInteger( &num );
	if ( arc.Loading() ) {
		pathlist.FreeObjectList();
		if ( num )
			pathlist.Resize( num );
		distanceToNextNode.FreeObjectList();
		dirToNextNode.FreeObjectList();
	}
	for ( i = 1; i <= num; i++ ) {
		if ( arc.Loading() )
			pathlist.AddObject( node );

		arc.ArchiveSafePointer( pathlist.AddressOfObjectAt( i ) );
	}

	distanceToNextNode.Archive( arc );
	dirToNextNode.Archive( arc );

	arc.ArchiveFloat( &pathlength );
	arc.ArchiveSafePointer( &from );
	arc.ArchiveSafePointer( &to );
	arc.ArchiveInteger( &nextnode );
}

typedef SafePtr<Path> PathPtr;

#endif /* path.h */
