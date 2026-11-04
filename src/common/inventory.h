#ifndef __INVENTORY_H__
#define __INVENTORY_H__

#include "class.h"
#include "str.h"
#include "vector.h"
#include "container.h"

#define EQUIP_LEFT	1
#define EQUIP_RIGHT	2
#define EQUIP_DUAL	4
#define EQUIP_USE	8
#define EQUIP_NONE	16

#define INV_ALIGN_LEFT	1
#define INV_ALIGN_RIGHT	2

#define INV_CASCADE_LEFT	0
#define INV_CASCADE_RIGHT	1

#define INV_MOVE_BOB	1
#define INV_MOVE_SPIN	2

#define INV_SOUND_SELECT	0
#define INV_SOUND_REJECT	1
#define INV_SOUND_CHANGE	2

class UIReggedMaterial;

class item_properties_t : public Class {
public:
	float  scale;
	Vector angles;
	Vector angleDeltas;
	Vector rotateOffset;
	Vector offset;
	int    move;
	str    model;
	str    anim;

	item_properties_t();
};

class inventory_item_t : public Class {
public:
	str               name;
	str               ammo;
	int               equip;
	int               width;
	int               height;
	int               barWidth;
	int               barHeight;
	int               barOffsetY;
	int               barOffsetX;
	float             modelWindowX;
	float             modelWindowY;
	float             modelWindowWidth;
	float             modelWindowHeight;
	bool              selItemShaderOnTop;
	bool              checkAmmo;
	str               command;
	item_properties_t hudProps;
	item_properties_t invProps;
	UIReggedMaterial *bgShader;
	UIReggedMaterial *barShader;
	UIReggedMaterial *selItemShader;

	inventory_item_t();
	~inventory_item_t();
};

class inventory_type_t {
public:
	str                           name;
	bool                          bgTile;
	UIReggedMaterial             *buttonShader;
	UIReggedMaterial             *bgShader;
	UIReggedMaterial             *hoverShader;
	UIReggedMaterial             *selShader;
	Container<inventory_item_t *> items;

	inventory_type_t();
	inventory_type_t( inventory_type_t &type );
	~inventory_type_t();
	int IndexOfItemPtr( inventory_item_t *item );
};

class inventory_t {
public:
	int                           invWidth;
	int                           invHeight;
	int                           invHorizOffset;
	int                           invVertOffset;
	int                           invAlign;
	int                           invCascade;
	str                           invSelectSound;
	str                           invRejectSound;
	str                           invChangeSound;
	Container<inventory_type_t *> types;

	inventory_t();
	~inventory_t();
	void Clear( void );
	void operator=( inventory_t &inv );
};

extern inventory_t client_inv;
extern inventory_t s_processed_inv;

qboolean          CL_HasInventoryItem( const char *name );
int               CL_GetInvItemIndex( const char *name );
char             *CL_GetInvItemName( int index );
void              CL_AmmoCount( const char *name, int *amount, int *max_amount );
inventory_item_t *CL_GetInvItemByName( inventory_t *inv, const char *name );
bool              CL_LoadInventory( const char *filename, inventory_t *inv );

#endif
