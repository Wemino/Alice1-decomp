//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Base class for a dynamic array.  Allows adding, removing, index of,
// and finding of entries with specified value.  Originally created for
// cataloging entities, but pointers to objects that may be removed at
// any time are bad to keep around, so only entity numbers should be
// used in the future.
//

#include "container.h"
#include "listener.h"

class Actor;
class Ammo;
class AutoScrollImage;
struct beamEnt_t;
class bind_item_t;
class Binding;
class Camera;
class commandtime_t;
class Conditional;
class CThread;
class emittertime_t;
class Entity;
class GameScript;
class GravPath;
class GravPathNode;
class inventory_item_t;
class inventory_type_t;
class linkstring;
class Menu;
class PathNode;
struct pointer_fixup_t;
struct script_label_t;
class Sentient;
class spawnthing_t;
class State;
class TargetList;
class UIKeyCmd;
class UIListCtrlItem;
class UIListItem;
class uipopup_describe;
class uipull_describe;
class UIReggedMaterial;
class UIWidget;

template int Container<EventVar>::NumObjects( void );
template int Container<EventArgDef>::NumObjects( void );
template EventVar &Container<EventVar>::ObjectAt( int index );
template Container<str>::~Container();
template Container<str>::Container();
template int Container<str>::AddObject( const str &obj );
template int Container<str>::NumObjects( void );
template void Container<str>::ClearObjectList( void );
template str &Container<str>::ObjectAt( int index );
template void Container<str>::Resize( int maxelements );
template int Container<UIWidget *>::NumObjects( void );
template void Container<UIWidget *>::RemoveObject( UIWidget *const &obj );
template int Container<Menu *>::NumObjects( void );
template void Container<Menu *>::RemoveObject( Menu *const &obj );
template Container<Menu *>::Container();
template void Container<Menu *>::RemoveObjectAt( int index );
template int Container<int>::NumObjects( void );
template int &Container<int>::ObjectAt( int index );
template int Container<inventory_item_t *>::NumObjects( void );
template void Container<inventory_item_t *>::RemoveObjectAt( int index );
template int Container<inventory_type_t *>::NumObjects( void );
template int Container<uipopup_describe *>::NumObjects( void );
template Container<UIWidget *>::~Container();
template Container<UIWidget *>::Container();
template void Container<str *>::Resize( int maxelements );
template void Container<UIWidget *>::Resize( int maxelements );
template Container<str *>::~Container();
template int Container<Camera *>::IndexOfObject( Camera *const &obj );
template int Container<UIListCtrlItem *>::IndexOfObject( UIListCtrlItem *const &obj );
template int Container<spawnthing_t *>::NumObjects( void );
template spawnthing_t *&Container<spawnthing_t *>::ObjectAt( int index );
template int Container<Actor *>::NumObjects( void );
template Actor *&Container<Actor *>::ObjectAt( int index );
template str *&Container<str *>::ObjectAt( int index );
template int Container<bind_item_t *>::NumObjects( void );
template int Container<Binding *>::NumObjects( void );
template Container<Binding *>::Container();
template int Container<Binding *>::IndexOfObject( Binding *const &obj );
template Binding *&Container<Binding *>::ObjectAt( int index );
template void Container<Binding *>::RemoveObjectAt( int index );
template int Container<UIListCtrlItem *>::NumObjects( void );
template int Container<UIKeyCmd *>::NumObjects( void );
template int Container<Conditional *>::NumObjects( void );
template Conditional *&Container<Conditional *>::ObjectAt( int index );
template CThread *&Container<CThread *>::ObjectAt( int index );
template int Container<str *>::NumObjects( void );
template int Container<UIReggedMaterial *>::NumObjects( void );
template UIReggedMaterial *&Container<UIReggedMaterial *>::ObjectAt( int index );
template void Container<UIReggedMaterial *>::RemoveObjectAt( int index );
template int Container<AutoScrollImage>::NumObjects( void );
template int Container<const char *>::NumObjects( void );

template int Container<CThread *>::NumObjects( void );
template void Container<CThread *>::RemoveObjectAt( int index );
template void Container<CThread *>::FreeObjectList( void );
template int Container<CThread *>::AddObject( CThread *const &obj );
template int Container<Event *>::NumObjects( void );
template int Container<Event *>::AddObject( Event *const &obj );
template int Container<Ammo *>::NumObjects( void );

template Ammo *&Container<Ammo *>::ObjectAt( int index );
template Container<UIKeyCmd *>::~Container();
template Container<uipopup_describe *>::~Container();
template int Container<UIListItem *>::NumObjects( void );
template UIListItem *&Container<UIListItem *>::ObjectAt( int index );
template void Container<UIListItem *>::Resize( int maxelements );
template void Container<UIListItem *>::RemoveObjectAt( int index );
template int Container<UIListItem>::NumObjects( void );
template int Container<SafePtr<Entity> >::NumObjects( void );
template SafePtr<Entity> &Container<SafePtr<Entity> >::ObjectAt( int index );
template int Container<GravPath *>::NumObjects( void );
template int Container<UIWidget *>::IndexOfObject( UIWidget *const &obj );
template const char *&Container<const char *>::ObjectAt( int index );
template GravPath *&Container<GravPath *>::ObjectAt( int index );
template int Container<GravPath *>::IndexOfObject( GravPath *const &obj );
template TargetList *&Container<TargetList *>::ObjectAt( int index );
template GameScript *&Container<GameScript *>::ObjectAt( int index );
template Event *&Container<Event *>::ObjectAt( int index );
template int Container<str>::IndexOfObject( const str &obj );
template Container<int>::~Container();
template int Container<int>::IndexOfObject( const int &obj );

template int Container<linkstring *>::NumObjects( void );
template linkstring *&Container<linkstring *>::ObjectAt( int index );

template Container<UIListCtrlItem *>::~Container();
template void Container<int>::Resize( int maxelements );
template int Container<TargetList *>::NumObjects( void );
template int Container<GameScript *>::NumObjects( void );
template void Container<GameScript *>::Resize( int maxelements );
template EventArgDef &Container<EventArgDef>::ObjectAt( int index );
template float &Container<float>::ObjectAt( int index );
template SafePtr<PathNode> &Container<SafePtr<PathNode> >::ObjectAt( int index );
template Container<EventArgDef>::~Container();
template Container<UIReggedMaterial *>::Container();
template Container<UIReggedMaterial *>::~Container();
template void Container<UIReggedMaterial *>::Resize( int maxelements );
template Container<Container<uipopup_describe *> *>::~Container();
template Container<Container<uipopup_describe *> *>::Container();
template Container<UIListItem *>::Container();
template Container<UIListItem *>::~Container();
template Container<EventVar>::~Container();
template Container<linkstring *>::Container();
template Container<linkstring *>::~Container();
template void Container<linkstring *>::RemoveObjectAt( int index );
template int Container<char *>::AddObject( char *const & );
template Container<char *>::~Container();
template Container<char *>::Container();
template int Container<char *>::NumObjects( void );
template void Container<spawnthing_t *>::Resize( int maxelements );
template Container<spawnthing_t *>::~Container();
template Container<Class *>::~Container();
template Container<pointer_fixup_t *>::~Container();
template Container<GameScript *>::~Container();
template Container<SafePtr<GravPathNode> >::~Container();
template Container<TargetList *>::~Container();
template Container<Ammo *>::~Container();
template Container<State *>::~Container();
template Container<inventory_item_t *>::~Container();
template Container<Event *>::~Container();
template int Container<str *>::AddObject( str *const &obj );
template Container<inventory_type_t *>::~Container();
template Container<bind_item_t *>::~Container();
template Container<Binding *>::~Container();
template void Container<Binding *>::Resize( int maxelements );
template Container<Menu *>::~Container();
template Container<uipull_describe *>::Container();
template char *&Container<char *>::ObjectAt( int index );
template void Container<char *>::RemoveObjectAt( int index );
template void Container<uipull_describe *>::RemoveObjectAt( int index );
template void Container<Menu *>::Resize( int maxelements );
template int Container<Menu *>::AddObject( Menu *const &obj );
template void Container<Container<uipopup_describe *> *>::Resize( int maxelements );
template void Container<linkstring *>::Resize( int maxelements );
template void Container<char *>::Resize( int maxelements );
template void Container<emittertime_t *>::Resize( int maxelements );
template void Container<commandtime_t *>::Resize( int maxelements );
template Container<uipull_describe *>::~Container();
template void Container<Event *>::Resize( int maxelements );
template Container<script_label_t *>::~Container();
template Container<GravPath *>::~Container();
template Container<Camera *>::~Container();
template int Container<script_label_t *>::NumObjects( void );
template int Container<Camera *>::NumObjects( void );
template int Container<emittertime_t *>::NumObjects( void );
template emittertime_t *&Container<emittertime_t *>::ObjectAt( int index );
template void Container<emittertime_t *>::RemoveObjectAt( int index );
template void Container<spawnthing_t *>::ClearObjectList( void );
template int Container<commandtime_t *>::NumObjects( void );
template commandtime_t *&Container<commandtime_t *>::ObjectAt( int index );
template script_label_t *&Container<script_label_t *>::ObjectAt( int index );
template void Container<int>::RemoveObjectAt( int index );
template int Container<beamEnt_t *>::NumObjects( void );
template beamEnt_t *&Container<beamEnt_t *>::ObjectAt( int index );
template int Container<SafePtr<PathNode> >::NumObjects( void );
template int Container<Container<uipopup_describe *> *>::NumObjects( void );
template Container<uipopup_describe *> *&Container<Container<uipopup_describe *> *>::ObjectAt( int index );
template void Container<Container<uipopup_describe *> *>::RemoveObjectAt( int index );
template int Container<Sentient *>::NumObjects( void );
template Sentient *&Container<Sentient *>::ObjectAt( int index );
template int Container<SafePtr<GravPathNode> >::NumObjects( void );
template SafePtr<GravPathNode> &Container<SafePtr<GravPathNode> >::ObjectAt( int index );
template Container<beamEnt_t *>::~Container();
template Container<commandtime_t *>::~Container();
template str *Container<str>::AddressOfObjectAt( int index );
template SafePtr<Entity> *Container<SafePtr<Entity> >::AddressOfObjectAt( int index );
template void Container<Entity *>::RemoveObjectAt( int index );
template void Container<Sentient *>::RemoveObjectAt( int index );
template Camera *&Container<Camera *>::ObjectAt( int index );
template Class *&Container<Class *>::ObjectAt( int index );
template SafePtr<PathNode> *Container<SafePtr<PathNode> >::AddressOfObjectAt( int index );
template SafePtr<GravPathNode> *Container<SafePtr<GravPathNode> >::AddressOfObjectAt( int index );
template void Container<int>::ClearObjectList( void );
template int *Container<int>::AddressOfObjectAt( int index );
template Entity **Container<Entity *>::AddressOfObjectAt( int index );
template Container<emittertime_t *>::~Container();
template Container<emittertime_t *>::Container();
template void Container<commandtime_t *>::RemoveObjectAt( int index );
template void Container<GameScript *>::RemoveObjectAt( int index );
template void Container<GravPath *>::RemoveObjectAt( int index );
template Container<SafePtr<Entity> >::~Container();
template Container<Sentient *>::~Container();
template int Container<Class *>::NumObjects( void );
template int Container<pointer_fixup_t *>::NumObjects( void );
template pointer_fixup_t *&Container<pointer_fixup_t *>::ObjectAt( int index );
template void Container<UIListCtrlItem *>::SetObjectAt( int index, UIListCtrlItem *const &obj );
template void Container<Class *>::SetObjectAt( int index, Class *const &obj );
template void Container<float>::SetObjectAt( int index, const float &obj );
template void Container<Vector>::SetObjectAt( int index, const Vector &obj );
template int Container<Sentient *>::IndexOfObject( Sentient *const &obj );
template int Container<Class *>::IndexOfObject( Class *const &obj );
template Vector *Container<Vector>::AddressOfObjectAt( int index );
template void Container<Vector>::ClearObjectList( void );
template int Container<int>::AddUniqueObject( const int &obj );
template void Container<uipopup_describe *>::Resize( int maxelements );
template void Container<uipull_describe *>::Resize( int maxelements );
template int Container<uipopup_describe *>::AddObject( uipopup_describe *const &obj );
template uipopup_describe *&Container<uipopup_describe *>::ObjectAt( int index );
template void Container<uipopup_describe *>::RemoveObjectAt( int index );
template int Container<int>::AddObject( const int &obj );
template int Container<Container<uipopup_describe *> *>::AddObject( Container<uipopup_describe *> *const &obj );
template int Container<UIListItem *>::AddObject( UIListItem *const &obj );
template int Container<linkstring *>::AddObject( linkstring *const &obj );
template int Container<emittertime_t *>::AddObject( emittertime_t *const &obj );
template int Container<spawnthing_t *>::AddObject( spawnthing_t *const &obj );
template int Container<script_label_t *>::AddObject( script_label_t *const &obj );
template float *Container<float>::AddressOfObjectAt( int index );
template void Container<float>::ClearObjectList( void );
template int Container<GameScript *>::AddObject( GameScript *const &obj );

#if defined( GAME_DLL )

#include "archive.h"

template <> void Container<float>::Archive( Archiver &arc ) {
	int i, num;

	if ( arc.Loading() ) {
		ClearObjectList();
		arc.ArchiveInteger( &num );
		Resize( num );
	} else {
		num = numobjects;
		arc.ArchiveInteger( &num );
	}
	for ( i = 1; i <= num; i++ ) {
		arc.ArchiveFloat( AddressOfObjectAt( i ) );
	}
}

template <> void Container<Vector>::Archive( Archiver &arc ) {
	int i, num;

	if ( arc.Loading() ) {
		ClearObjectList();
		arc.ArchiveInteger( &num );
		Resize( num );
	} else {
		num = numobjects;
		arc.ArchiveInteger( &num );
	}
	for ( i = 1; i <= num; i++ ) {
		arc.ArchiveVector( AddressOfObjectAt( i ) );
	}
}

#endif

template Container<str *>::Container();
template Container<UIKeyCmd *>::Container();
template void Container<UIWidget *>::ClearObjectList( void );
template int Container<UIWidget *>::AddObject( UIWidget *const &obj );
template int Container<UIReggedMaterial *>::AddObject( UIReggedMaterial *const &obj );
template Container<GameScript *>::Container();
template Container<script_label_t *>::Container();
template Container<CThread *>::Container();
template Container<Event *>::Container();
template Container<uipopup_describe *>::Container();
template Container<int>::Container();
template int Container<uipull_describe *>::AddObject( uipull_describe *const &obj );
template int Container<Binding *>::AddObject( Binding *const &obj );
