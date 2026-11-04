#include "uiwindowmanager.h"
#include "script.h"
#include "inventory.h"
extern "C" {
#include "client.h"
}

struct equip_t {
	const char *name;
	int         flags;
};

static equip_t s_equipTable[] = {
	{ "left", EQUIP_LEFT },
	{ "right", EQUIP_RIGHT },
	{ "dual", EQUIP_DUAL },
	{ "use", EQUIP_USE },
	{ "none", EQUIP_NONE },
	{ NULL, 0 }
};

class invlistener : public Listener {
public:
	CLASS_PROTOTYPE( invlistener );
	inventory_t      *inventory;
	inventory_type_t *curtype;
	inventory_item_t *curitem;
	int               width;
	int               height;
	int               barWidth;
	int               barHeight;
	int               barOffsetX;
	int               barOffsetY;

	invlistener() {}
	invlistener( inventory_t *inv ) {
		inventory = inv;
		curtype = NULL;
	}
	bool Load( Script &script );
	void verify_curitem( void );
	void verify_curtype( void );
	void OpenBrace( Event *ev );
	void CloseBrace( Event *ev );
	void verify_one_arg( Event *ev );
	void Equip( Event *ev );
	void Typedef( Event *ev );
	void ModelWindow( Event *ev );
	void Item( Event *ev );
	void InvAlign( Event *ev );
	void InvCascade( Event *ev );
	void Move( Event *ev );
	void HudMove( Event *ev );
	void SelItemShaderOnTop( Event *ev );
	void InvWidth( Event *ev );
	void InvHeight( Event *ev );
	void InvHorizOffset( Event *ev );
	void InvVertOffset( Event *ev );
	void InvSelectSound( Event *ev );
	void InvRejectSound( Event *ev );
	void InvChangeSound( Event *ev );
	void Width( Event *ev );
	void Height( Event *ev );
	void BarWidth( Event *ev );
	void BarHeight( Event *ev );
	void BarOffsetY( Event *ev );
	void BarOffsetX( Event *ev );
	void Ammo( Event *ev );
	void Model( Event *ev );
	void HudModel( Event *ev );
	void Anim( Event *ev );
	void HudAnim( Event *ev );
	void Scale( Event *ev );
	void HudScale( Event *ev );
	void Angles( Event *ev );
	void HudAngles( Event *ev );
	void AngleDeltas( Event *ev );
	void HudAngleDeltas( Event *ev );
	void RotateOffset( Event *ev );
	void HudRotateOffset( Event *ev );
	void Offset( Event *ev );
	void HudOffset( Event *ev );
	void Command( Event *ev );
	void CheckAmmo( Event *ev );
	void ButtonShader( Event *ev );
	void HoverShader( Event *ev );
	void SelShader( Event *ev );
	void Background( Event *ev );
	void BackgroundTile( Event *ev );
	void BGShader( Event *ev );
	void SelItemShader( Event *ev );
	void BarShader( Event *ev );
};

Event evi_inv_changesound( "inv_changesound", EV_DEFAULT, "s", "soundname", "Set the sound to play when the inventory changes items" );
Event evi_inv_selectsound( "inv_selectsound", EV_DEFAULT, "s", "soundname", "Set the sound to play when an inventory item is selected" );
Event evi_inv_rejectsound( "inv_rejectsound", EV_DEFAULT, "s", "soundname", "Set the sound to play when an invalid inventory item is selected" );
Event evi_inv_width( "inv_width", EV_DEFAULT, "i", "width", "Specifies the width of each of the main inv buttons" );
Event evi_inv_height( "inv_height", EV_DEFAULT, "i", "height", "Specifies the height of each of the main inv buttons" );
Event evi_inv_vertical_offset( "inv_vert_offset", EV_DEFAULT, "i", "offset", "Specifies the vertical offset from the top of the screen for the inventory" );
Event evi_inv_horizontal_offset( "inv_horiz_offset", EV_DEFAULT, "i", "offset", "Specifies the horizontal offset from the right of the screen for the inventory" );
Event evi_inv_align( "inv_align", EV_DEFAULT, "s", "side", "Specifies the horizontal offset from the right of the screen for the inventory" );
Event evi_inv_cascade( "inv_cascade", EV_DEFAULT, "s", "side", "Specifies the side which to cascade inventory items" );
Event evi_typedef( "typedef", EV_DEFAULT, "s", "type", "Specifies which class of item you're editing" );
Event evi_openbrace( "{", EV_DEFAULT, NULL, NULL, "Open brace, useless" );
Event evi_closebrace( "}", EV_DEFAULT, NULL, NULL, "Close brace, useless" );
Event evi_button_shader( "button_shader", EV_DEFAULT, "s", "shader", "The shader for the class button" );
Event evi_hover_shader( "hover_shader", EV_DEFAULT, "s", "shader", "The shader for the class button when hovering" );
Event evi_sel_shader( "sel_shader", EV_DEFAULT, "s", "shader", "The shader for the class button when selected" );
Event evi_bg( "bg", EV_DEFAULT, "s", "shader", "Shader for the background of the class submenu" );
Event evi_bg_tile( "bg_tile", EV_DEFAULT, NULL, NULL, "Specifies to tile the background of the class submenu" );
Event evi_width( "width", EV_DEFAULT, "i", "width", "The width of the current item, or default width of all items depending on context" );
Event evi_height( "height", EV_DEFAULT, "i", "height", "The height of the current item, or default width of all items depending on context" );
Event evi_barwidth( "barwidth", EV_DEFAULT, "i", "width", "The width of the current item's ammo bar or default width of all items bar's depending on context" );
Event evi_barheight( "barheight", EV_DEFAULT, "i", "barheight", "The height of the current item's ammo bar, or default width of all items bar's depending on context" );
Event evi_baroffsetx( "baroffsetx", EV_DEFAULT, "i", "width", "The x offset used to calculate ammo bar" );
Event evi_baroffsety( "baroffsety", EV_DEFAULT, "i", "width", "The y offset used to calculate ammo bar" );
Event evi_item( "item", EV_DEFAULT, "s", "item_name", "The name of the current item" );
Event evi_ammo( "ammo", EV_DEFAULT, "s", "ammo_name", "The name of the current item's ammo" );
Event evi_equip( "equip", EV_DEFAULT, "sSSSSSSSSS", "use use use use use use use use use use", "Which ways you can use this item" );
Event evi_checkammo( "checkammo", EV_DEFAULT, "b", "bool", "Check if the weapon has ammo before using it" );
Event evi_command( "command", EV_DEFAULT, "s", "command", "Command to execute" );
Event evi_model( "model", EV_DEFAULT, "s", "name", "Which model this item is" );
Event evi_anim( "anim", EV_DEFAULT, "s", "anim", "Which anim this item uses" );
Event evi_scale( "scale", EV_DEFAULT, "f", "scale", "How much to scale the model" );
Event evi_angles( "angles", EV_DEFAULT, "v", "angles", "The orientation of the model" );
Event evi_angledeltas( "angledeltas", EV_DEFAULT, "v", "angles", "How to spin or bob the model" );
Event evi_move( "move", EV_DEFAULT, "s", "movetype", "How to move the model when selected.\n either bob or spin" );
Event evi_rotateoffset( "rotateoffset", EV_DEFAULT, "v", "offset", "Offsets the origin of the model for rotation" );
Event evi_offset( "offset", EV_DEFAULT, "v", "offset", "Offsets the origin of the model for moving" );
Event evi_hudmodel( "hudmodel", EV_DEFAULT, "s", "name", "Which model this item is" );
Event evi_hudanim( "hudanim", EV_DEFAULT, "s", "anim", "Which anim this item uses" );
Event evi_hudscale( "hudscale", EV_DEFAULT, "f", "scale", "How much to scale the model" );
Event evi_hudangles( "hudangles", EV_DEFAULT, "v", "angles", "The orientation of the model" );
Event evi_hudangledeltas( "hudangledeltas", EV_DEFAULT, "v", "angles", "How to spin or bob the model" );
Event evi_hudmove( "hudmove", EV_DEFAULT, "s", "movetype", "How to move the model when selected.\n either bob or spin" );
Event evi_hudrotateoffset( "hudrotateoffset", EV_DEFAULT, "v", "offset", "Offsets the origin of the model for rotation" );
Event evi_hudoffset( "hudoffset", EV_DEFAULT, "v", "offset", "Offsets the origin of the model for moving" );
Event evi_bgshader( "bgshader", EV_DEFAULT, "s", "shader", "Shader to draw on the background of the item widget" );
Event evi_barshader( "barshader", EV_DEFAULT, "s", "shader", "Shader to draw on the background of the item widget to display ammo counts" );
Event evi_selitemshader( "selitem_shader", EV_DEFAULT, "s", "shader", "The shader for an item that is currently selected in the class submenu" );
Event evi_selitemshaderontop( "selitem_shaderontop", EV_DEFAULT, NULL, NULL, "Whether the sel shader should be rendered after the model" );
Event evi_modelwindow( "modelwindow", EV_DEFAULT, "ffff", "x y width height", "Specifies the dimensions of the model window for the inventory in normalized coordinates" );

inventory_t s_processed_inv;

CLASS_DECLARATION( Listener, invlistener, NULL ) {
	{ &evi_inv_width, &invlistener::InvWidth },
	{ &evi_inv_height, &invlistener::InvHeight },
	{ &evi_inv_vertical_offset, &invlistener::InvVertOffset },
	{ &evi_inv_horizontal_offset, &invlistener::InvHorizOffset },
	{ &evi_inv_selectsound, &invlistener::InvSelectSound },
	{ &evi_inv_rejectsound, &invlistener::InvRejectSound },
	{ &evi_inv_changesound, &invlistener::InvChangeSound },
	{ &evi_inv_align, &invlistener::InvAlign },
	{ &evi_inv_cascade, &invlistener::InvCascade },
	{ &evi_typedef, &invlistener::Typedef },
	{ &evi_openbrace, &invlistener::OpenBrace },
	{ &evi_closebrace, &invlistener::CloseBrace },
	{ &evi_button_shader, &invlistener::ButtonShader },
	{ &evi_hover_shader, &invlistener::HoverShader },
	{ &evi_sel_shader, &invlistener::SelShader },
	{ &evi_bg, &invlistener::Background },
	{ &evi_bg_tile, &invlistener::BackgroundTile },
	{ &evi_width, &invlistener::Width },
	{ &evi_height, &invlistener::Height },
	{ &evi_barwidth, &invlistener::BarWidth },
	{ &evi_barheight, &invlistener::BarHeight },
	{ &evi_baroffsetx, &invlistener::BarOffsetX },
	{ &evi_baroffsety, &invlistener::BarOffsetY },
	{ &evi_item, &invlistener::Item },
	{ &evi_ammo, &invlistener::Ammo },
	{ &evi_equip, &invlistener::Equip },
	{ &evi_checkammo, &invlistener::CheckAmmo },
	{ &evi_command, &invlistener::Command },
	{ &evi_bgshader, &invlistener::BGShader },
	{ &evi_barshader, &invlistener::BarShader },
	{ &evi_selitemshader, &invlistener::SelItemShader },
	{ &evi_selitemshaderontop, &invlistener::SelItemShaderOnTop },
	{ &evi_modelwindow, &invlistener::ModelWindow },
	{ &evi_model, &invlistener::Model },
	{ &evi_anim, &invlistener::Anim },
	{ &evi_move, &invlistener::Move },
	{ &evi_rotateoffset, &invlistener::RotateOffset },
	{ &evi_offset, &invlistener::Offset },
	{ &evi_scale, &invlistener::Scale },
	{ &evi_angles, &invlistener::Angles },
	{ &evi_angledeltas, &invlistener::AngleDeltas },
	{ &evi_hudmodel, &invlistener::HudModel },
	{ &evi_hudanim, &invlistener::HudAnim },
	{ &evi_hudmove, &invlistener::HudMove },
	{ &evi_hudrotateoffset, &invlistener::HudRotateOffset },
	{ &evi_hudoffset, &invlistener::HudOffset },
	{ &evi_hudscale, &invlistener::HudScale },
	{ &evi_hudangles, &invlistener::HudAngles },
	{ &evi_hudangledeltas, &invlistener::HudAngleDeltas },
	{ NULL, NULL }
};

void invlistener::verify_curitem( void ) {
	if ( !curitem ) {
		throw "no current item";
	}
}

void invlistener::verify_curtype( void ) {
	if ( !curtype ) {
		throw "no current type";
	}
}

void invlistener::OpenBrace( Event *ev ) {
}

void invlistener::CloseBrace( Event *ev ) {
}

void invlistener::verify_one_arg( Event *ev ) {
	if ( ev->NumArgs() != 1 ) {
		throw "bad arg count";
	}
}

void invlistener::SelItemShaderOnTop( Event *ev ) {
	verify_curitem();
	curitem->selItemShaderOnTop = true;
}

qboolean CL_HasInventoryItem( const char *name ) {
	int i;
	int item;

	for ( i = 0; i < MAX_INVENTORY; i++ ) {
		item = cl.snap.ps.inventory_name_index[i];
		if ( item && !str::icmp( name, CL_ConfigString( CS_ITEMS + item ) ) ) {
			return qtrue;
		}
	}

	return qfalse;
}

int CL_GetInvItemIndex( const char *name ) {
	int i;
	int item;

	for ( i = 0; i < MAX_INVENTORY; i++ ) {
		item = cl.snap.ps.inventory_name_index[i];
		if ( item && !str::icmp( name, CL_ConfigString( CS_ITEMS + item ) ) ) {
			return item;
		}
	}

	return -1;
}

char *CL_GetInvItemName( int index ) {
	int i;
	int item;

	for ( i = 0; i < MAX_INVENTORY; i++ ) {
		item = cl.snap.ps.inventory_name_index[i];
		if ( item == index ) {
			return CL_ConfigString( CS_ITEMS + item );
		}
	}

	return NULL;
}

void CL_AmmoCount( const char *name, int *amount, int *max_amount ) {
	int i;
	int ammo;

	*amount = 0;
	*max_amount = 0;

	for ( i = 0; i < MAX_AMMO; i++ ) {
		ammo = cl.snap.ps.ammo_name_index[i];
		if ( ammo && !str::icmp( name, CL_ConfigString( CS_ITEMS + ammo ) ) ) {
			*amount = cl.snap.ps.ammo_amount[i];
			*max_amount = cl.snap.ps.max_ammo_amount[i];
			return;
		}
	}
}

void inventory_t::Clear( void ) {
	int               i;
	inventory_type_t *type;

	for ( i = types.NumObjects(); i > 0; i-- ) {
		type = types.ObjectAt( i );
		types.RemoveObjectAt( i );
		if ( type ) {
			delete type;
		}
	}
}

void inventory_t::operator=( inventory_t &inv ) {
	int               i;
	inventory_type_t *type;

	Clear();

	invWidth = inv.invWidth;
	invHeight = inv.invHeight;
	invHorizOffset = inv.invHorizOffset;
	invVertOffset = inv.invVertOffset;
	invAlign = inv.invAlign;
	invCascade = inv.invCascade;
	invRejectSound = inv.invRejectSound;
	invSelectSound = inv.invSelectSound;
	invChangeSound = inv.invChangeSound;

	for ( i = 1; i <= inv.types.NumObjects(); i++ ) {
		type = inv.types.ObjectAt( i );
		type = new inventory_type_t( *type );
		types.AddObject( type );
	}
}

int inventory_type_t::IndexOfItemPtr( inventory_item_t *item ) {
	int i;

	for ( i = 1; i <= items.NumObjects(); i++ ) {
		if ( item == items.ObjectAt( i ) ) {
			return i;
		}
	}

	return 0;
}

bool invlistener::Load( Script &script ) {
	str token;
	str errortext;

	try {
		while ( script.TokenAvailable( true ) ) {
			token = script.GetToken( true );
			if ( !token.length() || !ValidEvent( token.c_str() ) ) {
				throw "invalid token";
			}

			Event *ev = new Event( token );
			while ( script.TokenAvailable( false ) ) {
				ev->AddToken( script.GetToken( false ) );
			}

			ProcessEvent( ev );
		}
	} catch ( const char *err ) {
		Com_Printf( "inv: error on line %d: %s\n", script.GetLineNumber(), err );
		inventory->Clear();
		return false;
	}

	try {
		int i;
		int j;
		str itemerror;

		if ( !inventory->invHeight || !inventory->invWidth ) {
			throw "type width/height not specified";
		}

		if ( !inventory->types.NumObjects() ) {
			return false;
		}

		for ( i = 1; i <= inventory->types.NumObjects(); i++ ) {
			inventory_type_t *type = inventory->types.ObjectAt( i );

			try {
				if ( !type->hoverShader ) {
					throw "no hover shader";
				}
				if ( !type->selShader ) {
					throw "no selected shader";
				}
				if ( !type->buttonShader ) {
					throw "no button shader";
				}
				if ( !type->name.length() ) {
					throw "no name";
				}
				if ( !type->items.NumObjects() ) {
					throw "no items";
				}

				for ( j = 1; j <= type->items.NumObjects(); j++ ) {
					inventory_item_t *item = type->items.ObjectAt( j );

					try {
						if ( !item->equip ) {
							throw "no equip types";
						}
						if ( !item->height || !item->width ) {
							throw "bad item width/height";
						}
						if ( !item->invProps.model.length() ) {
							throw "no model";
						}
						if ( !item->hudProps.model.length() ) {
							item->hudProps.model = item->invProps.model;
						}
						if ( !item->name.length() ) {
							throw "no name";
						}
					} catch ( const char *err ) {
						itemerror = "item " + item->name + ": " + err;
						throw itemerror.c_str();
					}
				}
			} catch ( const char *err ) {
				errortext = "type " + type->name + ": " + err;
				throw errortext.c_str();
			}
		}
	} catch ( const char *err ) {
		Com_Printf( "inv: error after load: %s\n", err );
		inventory->Clear();
		return false;
	}

	return true;
}

bool CL_LoadInventory( const char *filename, inventory_t *inv ) {
	Script script;

	Com_Printf( "Loading inventory...\n" );
	inv->Clear();

	invlistener listener( inv );
	script.LoadFile( filename );
	return listener.Load( script );
}

inventory_t::~inventory_t() {
	Clear();
}

inventory_item_t::~inventory_item_t() {
}

item_properties_t::item_properties_t() {
	scale = 1.0f;
	move = 0;
	angleDeltas = Vector( 45, 0, 0 );
}

void invlistener::InvAlign( Event *ev ) {
	str side;

	verify_one_arg( ev );
	side = ev->GetString( 1 );
	if ( !side.icmp( "left" ) ) {
		inventory->invAlign = INV_ALIGN_LEFT;
	} else if ( !side.icmp( "right" ) ) {
		inventory->invAlign = INV_ALIGN_RIGHT;
	} else {
		warning( "invlistener::Align", "Invalid align side '%s'\n", side.c_str() );
	}
}

void invlistener::InvCascade( Event *ev ) {
	str side;

	verify_one_arg( ev );
	side = ev->GetString( 1 );
	if ( !side.icmp( "left" ) ) {
		inventory->invCascade = INV_CASCADE_LEFT;
	} else if ( !side.icmp( "right" ) ) {
		inventory->invCascade = INV_CASCADE_RIGHT;
	} else {
		warning( "invlistener::Cascade", "Invalid cascade side '%s'\n", side.c_str() );
	}
}

void invlistener::InvWidth( Event *ev ) {
	verify_one_arg( ev );
	inventory->invWidth = ev->GetInteger( 1 );
}

void invlistener::InvHeight( Event *ev ) {
	verify_one_arg( ev );
	inventory->invHeight = ev->GetInteger( 1 );
}

void invlistener::InvVertOffset( Event *ev ) {
	verify_one_arg( ev );
	inventory->invVertOffset = ev->GetInteger( 1 );
}

void invlistener::InvHorizOffset( Event *ev ) {
	verify_one_arg( ev );
	inventory->invHorizOffset = ev->GetInteger( 1 );
}

void invlistener::InvSelectSound( Event *ev ) {
	verify_one_arg( ev );
	inventory->invSelectSound = ev->GetString( 1 );
}

void invlistener::InvRejectSound( Event *ev ) {
	verify_one_arg( ev );
	inventory->invRejectSound = ev->GetString( 1 );
}

void invlistener::InvChangeSound( Event *ev ) {
	verify_one_arg( ev );
	inventory->invChangeSound = ev->GetString( 1 );
}

void invlistener::ButtonShader( Event *ev ) {
	verify_one_arg( ev );
	verify_curtype();
	curtype->buttonShader = uWinMan.RegisterShader( ev->GetString( 1 ) );
}

void invlistener::HoverShader( Event *ev ) {
	verify_one_arg( ev );
	verify_curtype();
	curtype->hoverShader = uWinMan.RegisterShader( ev->GetString( 1 ) );
}

void invlistener::SelShader( Event *ev ) {
	verify_one_arg( ev );
	verify_curtype();
	curtype->selShader = uWinMan.RegisterShader( ev->GetString( 1 ) );
}

void invlistener::Background( Event *ev ) {
	verify_one_arg( ev );
	verify_curtype();
	curtype->bgShader = uWinMan.RegisterShader( ev->GetString( 1 ) );
}

void invlistener::BackgroundTile( Event *ev ) {
	verify_one_arg( ev );
	verify_curtype();
	curtype->bgShader = uWinMan.RegisterShader( ev->GetString( 1 ) );
	curtype->bgTile = true;
}

void invlistener::BGShader( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->bgShader = uWinMan.RegisterShader( ev->GetString( 1 ) );
}

void invlistener::SelItemShader( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->selItemShader = uWinMan.RegisterShader( ev->GetString( 1 ) );
}

void invlistener::BarShader( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->barShader = uWinMan.RegisterShader( ev->GetString( 1 ) );
}

void invlistener::Width( Event *ev ) {
	verify_one_arg( ev );
	if ( curitem )
		curitem->width = ev->GetInteger( 1 );
	else
		width = ev->GetInteger( 1 );
}

void invlistener::Height( Event *ev ) {
	verify_one_arg( ev );
	if ( curitem )
		curitem->height = ev->GetInteger( 1 );
	else
		height = ev->GetInteger( 1 );
}

void invlistener::BarWidth( Event *ev ) {
	verify_one_arg( ev );
	if ( curitem )
		curitem->barWidth = ev->GetInteger( 1 );
	else
		barWidth = ev->GetInteger( 1 );
}

void invlistener::BarHeight( Event *ev ) {
	verify_one_arg( ev );
	if ( curitem )
		curitem->barHeight = ev->GetInteger( 1 );
	else
		barHeight = ev->GetInteger( 1 );
}

void invlistener::BarOffsetY( Event *ev ) {
	verify_one_arg( ev );
	if ( curitem )
		curitem->barOffsetY = ev->GetInteger( 1 );
	else
		barOffsetY = ev->GetInteger( 1 );
}

void invlistener::BarOffsetX( Event *ev ) {
	verify_one_arg( ev );
	if ( curitem )
		curitem->barOffsetX = ev->GetInteger( 1 );
	else
		barOffsetX = ev->GetInteger( 1 );
}

void invlistener::Ammo( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->ammo = ev->GetString( 1 );
}

void invlistener::RotateOffset( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->invProps.rotateOffset = ev->GetVector( 1 );
}

void invlistener::HudRotateOffset( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->hudProps.rotateOffset = ev->GetVector( 1 );
}

void invlistener::Offset( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->invProps.offset = ev->GetVector( 1 );
}

void invlistener::HudOffset( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->hudProps.offset = ev->GetVector( 1 );
}

void invlistener::Command( Event *ev ) {
	verify_curitem();
	if ( ev->NumArgs() < 1 ) {
		throw "command needs one or more args";
	}

	curitem->command = ev->GetString( 1 );
}

void invlistener::CheckAmmo( Event *ev ) {
	verify_curitem();
	curitem->checkAmmo = ev->GetBoolean( 1 );
}

void invlistener::Equip( Event *ev ) {
	int i;
	int j;

	verify_curitem();
	if ( ev->NumArgs() < 1 ) {
		throw "equip needs one or more args";
	}

	curitem->equip = 0;
	for ( i = 1; i <= ev->NumArgs(); i++ ) {
		str arg = ev->GetString( i );

		for ( j = 0; s_equipTable[j].name; j++ ) {
			if ( arg == s_equipTable[j].name ) {
				curitem->equip |= s_equipTable[j].flags;
				break;
			}
		}

		if ( !s_equipTable[j].name ) {
			throw "bad equip arguments";
		}
	}
}

void invlistener::Model( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->invProps.model = ev->GetString( 1 );
}

void invlistener::ModelWindow( Event *ev ) {
	if ( ev->NumArgs() != 4 ) {
		throw "ModelWindow: bad arg count";
	}

	verify_curitem();
	curitem->modelWindowX = ev->GetFloat( 1 );
	curitem->modelWindowY = ev->GetFloat( 2 );
	curitem->modelWindowWidth = ev->GetFloat( 3 );
	curitem->modelWindowHeight = ev->GetFloat( 4 );
}

void invlistener::HudModel( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->hudProps.model = ev->GetString( 1 );
}

void invlistener::Anim( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->invProps.anim = ev->GetString( 1 );
}

void invlistener::HudAnim( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->hudProps.anim = ev->GetString( 1 );
}

void invlistener::Scale( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->invProps.scale = ev->GetFloat( 1 );
}

void invlistener::HudScale( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->hudProps.scale = ev->GetFloat( 1 );
}

void invlistener::Angles( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->invProps.angles = ev->GetVector( 1 );
}

void invlistener::HudAngles( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->hudProps.angles = ev->GetVector( 1 );
}

void invlistener::AngleDeltas( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->invProps.angleDeltas = ev->GetVector( 1 );
}

void invlistener::HudAngleDeltas( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();
	curitem->hudProps.angleDeltas = ev->GetVector( 1 );
}

void invlistener::Move( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();

	str move = ev->GetString( 1 );
	if ( move == "bob" ) {
		curitem->invProps.move = INV_MOVE_BOB;
	} else if ( move == "spin" ) {
		curitem->invProps.move = INV_MOVE_SPIN;
	} else {
		throw "bad move arguments";
	}
}

void invlistener::HudMove( Event *ev ) {
	verify_one_arg( ev );
	verify_curitem();

	str move = ev->GetString( 1 );
	if ( move == "bob" ) {
		curitem->hudProps.move = INV_MOVE_BOB;
	} else if ( move == "spin" ) {
		curitem->hudProps.move = INV_MOVE_SPIN;
	} else {
		throw "bad move arguments";
	}
}

inventory_item_t *CL_GetInvItemByName( inventory_t *inv, const char *name ) {
	int               i;
	int               j;
	inventory_type_t *type;
	inventory_item_t *item;

	if ( !inv ) {
		return NULL;
	}

	for ( i = 1; i <= inv->types.NumObjects(); i++ ) {
		type = inv->types.ObjectAt( i );
		for ( j = 1; j <= type->items.NumObjects(); j++ ) {
			item = type->items.ObjectAt( j );
			if ( !item ) {
				return NULL;
			}

			if ( !str::icmp( item->name, name ) ) {
				return item;
			}
		}
	}

	return NULL;
}

inventory_t::inventory_t() {
	invWidth = 100;
	invHeight = 100;
	invHorizOffset = 0;
	invVertOffset = 0;
	invAlign = INV_ALIGN_RIGHT;
	invCascade = INV_CASCADE_LEFT;
}

inventory_type_t::~inventory_type_t() {
}

inventory_type_t::inventory_type_t()
	: bgTile( false ), buttonShader( NULL ), bgShader( NULL ), hoverShader( NULL ), selShader( NULL ) {
}

inventory_type_t::inventory_type_t( inventory_type_t &type )
	: name( type.name ), bgTile( type.bgTile ), buttonShader( type.buttonShader ), bgShader( type.bgShader ),
	  hoverShader( type.hoverShader ), selShader( type.selShader ) {
	int i;

	for ( i = 1; i <= type.items.NumObjects(); i++ ) {
		items.AddObject( type.items.ObjectAt( i ) );
	}
}

inventory_item_t::inventory_item_t()
	: equip( 0 ), width( 0 ), height( 0 ), modelWindowX( 0 ), modelWindowY( 0 ), modelWindowWidth( 1.0f ), modelWindowHeight( 1.0f ),
	  selItemShaderOnTop( false ), checkAmmo( false ), bgShader( NULL ), barShader( NULL ), selItemShader( NULL ) {
}

void invlistener::Typedef( Event *ev ) {
	inventory_type_t *type;

	verify_one_arg( ev );

	str name = ev->GetString( 1 );

	type = new inventory_type_t;
	type->name = ev->GetString( 1 );
	type->bgTile = false;
	curtype = type;
	curitem = NULL;
	width = 0;
	height = 0;
	barWidth = 0;
	barHeight = 0;
	barOffsetX = 0;
	barOffsetY = 0;
	inventory->types.AddObject( type );
}

void invlistener::Item( Event *ev ) {
	inventory_item_t *item;

	verify_one_arg( ev );
	verify_curtype();

	item = new inventory_item_t;
	item->name = ev->GetString( 1 );
	item->width = width;
	item->height = height;
	item->barWidth = barWidth;
	item->barHeight = barHeight;
	item->barOffsetX = barOffsetX;
	item->barOffsetY = barOffsetY;
	item->equip = EQUIP_USE;
	curtype->items.AddObject( item );
	curitem = curtype->items.ObjectAt( curtype->items.NumObjects() );
}

float &( Vector::*Vector_index )( int index ) = &Vector::operator[];
