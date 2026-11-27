#include "alicehud.h"
#include "inventory.h"
#include "bg_public.h"

extern "C" {
#include "client.h"
}

typedef struct
{
	const char *name;
	const char *model;
} weaponbind_t;

#define WEAPONBIND_DEMONDICE	3

weaponbind_t weaponBinds[] = {
	{ "knife", "models/hud_foldout_knife.tik" },
	{ "cards", "models/hud_foldout_cards.tik" },
	{ "mallet", "models/hud_foldout_mallet.tik" },
	{ "demondice", "models/hud_foldout_dice1.tik" },
	{ "jackbomb", "models/hud_foldout_jackbomb.tik" },
	{ "icewand", "models/hud_foldout_icewand.tik" },
	{ "jacks", "models/hud_foldout_jacks.tik" },
	{ "eyestaff", "models/hud_foldout_eyestaff.tik" },
	{ "blunderbuss", "models/hud_foldout_blunderbuss.tik" },
	{ "watch", "models/hud_foldout_watchweapon.tik" }
};

int weaponBindNum = sizeof( weaponBinds ) / sizeof( weaponBinds[0] );

void AliceHud::Draw( void ) {
}

CLASS_DECLARATION( UIWidget, AliceHud, NULL ) {
	{ NULL, NULL }
};
AliceHud::AliceHud() {
	m_noInput = true;
}

void HUD_Riser::Draw( void ) {
	int   stat;
	int   time;
	float frac;

	m_angles[PITCH] = 0;
	m_angles[YAW] = 180;
	m_angles[ROLL] = 0;
	if ( m_playerStat != -1 ) {
		stat = cl.snap.ps.stats[m_playerStat];
		if ( m_targetValue != stat ) {
			m_startValue = m_currentValue;
			m_targetValue = stat;
			m_lerpTime = 500;
		}

		time = m_lerpTime - cls.frametime;
		if ( time > 0 ) {
			m_lerpTime = time;
			frac = time / 500.0;
			m_currentValue = (int)( m_startValue * frac + m_targetValue * ( 1 - frac ) );
			m_animFrame = max( 0, 100 - m_currentValue ) * 0.98;
		} else {
			m_currentValue = m_targetValue;
			m_startValue = m_targetValue;
			m_animFrame = max( 0, 100 - m_currentValue ) * 0.98;
		}
	} else {
		m_animFrame = 0;
	}

	if ( m_animFrame < 0 ) {
		m_animFrame = 0;
	}

	if ( m_animFrame > 100.0 ) {
		m_animFrame = 100;
	}

	DrawModel( vec3_origin, m_angles, m_animname.c_str(), (int)m_animFrame, 30, 0.268f, NULL, NULL, 0 );
}

void HUD_ItemFoldout::Draw( void ) {
	qshared_t  *shared;
	float       frac;

	m_angles[PITCH] = 0;
	m_angles[YAW] = 180;
	m_angles[ROLL] = 0;
	m_animFrame = 0;

	shared = CL_GetSharedHandle();
	if ( !shared ) {
		return;
	}

	if ( shared->rageBox ) {
		if ( !m_foldState || ( m_itemType != HUDITEM_RAGEBOX ) ) {
			setModelName( "models/hud_foldout_ragebox.tik" );
			setAnim( "idle", 0, 0 );
			m_maxValue = (int)shared->timeLeft;
			m_foldState = 1;
			m_foldTime = 200;
			m_itemType = HUDITEM_RAGEBOX;
		}
	} else if ( shared->glass ) {
		if ( !m_foldState || ( m_itemType != HUDITEM_GLASS ) ) {
			setModelName( "models/hud_foldout_glass.tik" );
			setAnim( "idle", 0, 0 );
			m_maxValue = (int)shared->timeLeft;
			m_foldState = 1;
			m_foldTime = 200;
			m_itemType = HUDITEM_GLASS;
		}
	} else if ( shared->tea ) {
		if ( !m_foldState || ( m_itemType != HUDITEM_TEA ) ) {
			setModelName( "models/hud_foldout_tea.tik" );
			setAnim( "idle", 0, 0 );
			m_maxValue = (int)shared->timeLeft;
			m_foldState = 1;
			m_foldTime = 200;
			m_itemType = HUDITEM_TEA;
		}
	} else if ( shared->pocketWatch ) {
		if ( !m_foldState || ( m_itemType != HUDITEM_WATCH ) ) {
			setModelName( "models/hud_foldout_watch.tik" );
			setAnim( "idle", 0, 0 );
			m_maxValue = (int)shared->timeLeft;
			m_foldState = 1;
			m_foldTime = 200;
			m_itemType = HUDITEM_WATCH;
		}
	} else if ( m_foldState == 1 ) {
		m_foldState = 2;
		m_foldTime = 200;
	} else if ( !m_foldState ) {
		return;
	}

	if ( m_foldState == 2 ) {
		if ( m_foldTime > 0 ) {
			frac = shared->timeLeft / m_maxValue;
			m_animFrame = max( 0, frac * 35.0 + 15.0 ) + 50.0;
			if ( shared->timeLeft <= 0 ) {
				m_foldState = 0;
				return;
			}
		} else {
			m_foldState = 0;
			m_itemType = HUDITEM_NONE;
			return;
		}
	} else if ( m_foldState == 1 ) {
		if ( m_foldTime > 0 ) {
			m_foldTime -= cls.frametime;
			frac = m_foldTime / 200.0;
			m_animFrame = max( 0, frac * 50.0 );
		} else {
			m_foldState = 2;
			m_foldTime = 1;
		}
	}

	if ( m_animFrame < 0 ) {
		m_animFrame = 0;
	}

	if ( m_animFrame > 100.0 ) {
		m_animFrame = 100;
	}

	DrawModel( vec3_origin, m_angles, m_animname.c_str(), (int)m_animFrame, 30, 0.268f, NULL, NULL, 0 );
}

void HUD_Watch::Draw( void ) {
	vec3_t lightoffset = { 200, -400, 300 };
	vec3_t lightcolor = { 1, 1, 1 };

	m_animFrame = 0;
	m_angles[PITCH] = 0;
	m_angles[YAW] = 180;
	m_angles[ROLL] = 0;
	setPos( 265, 205 );
	setSize( 640, 480 );
	setScale( 5 );
	DrawModel( vec3_origin, m_angles, m_animname.c_str(), (int)m_animFrame, 30, 0.268f, lightoffset, lightcolor, 3000 );
}


HUD_WeaponFoldout::HUD_WeaponFoldout() {
	m_foldTime = 0;
	m_weapon = 0;
	m_modelLoaded = true;
	m_isOpen = 1;
	m_foldState = 0;
	m_diceValue = 0;
}

void HUD_WeaponFoldout::Draw( void ) {
	int         weapon;
	char       *itemname;
	qshared_t  *shared;
	float       frame;
	float       frac;

	weapon = cl.snap.ps.activeItems[ITEM_NAME_WEAPON_RIGHT];
	itemname = NULL;
	shared = CL_GetSharedHandle();
	m_angles[PITCH] = 0;
	m_angles[YAW] = 180;
	m_angles[ROLL] = 0;

	if ( weapon != -1 ) {
		itemname = CL_GetInvItemName( weapon );
		if ( itemname ) {
			for ( weapon = 0; weapon < weaponBindNum; weapon++ ) {
				if ( !str::icmp( itemname, weaponBinds[weapon].name ) ) {
					break;
				}
			}

			if ( weapon == weaponBindNum ) {
				weapon = -1;
			}
		} else {
			weapon = -1;
		}
	}

	if ( !m_foldState ) {
		if ( ( m_weapon != -1 ) && ( weapon != -1 ) && ( m_weapon != weapon ) ) {
			m_weapon = weapon;
			frame = m_animFrame;
			setModelName( weaponBinds[weapon].model );
			setAnim( "idle", 0, 0 );
			m_animFrame = frame;
			m_diceValue = 0;
		}

		if ( shared && ( weapon == WEAPONBIND_DEMONDICE ) && shared->demonDice ) {
			if ( shared->demonDice != m_diceValue ) {
				str model( "models/hud_foldout_dice" );

				model += shared->demonDice;
				model += ".tik";
				setModelName( model.c_str() );
			}

			m_diceValue = shared->demonDice;
		}

		if ( ( m_weapon != -1 ) && ( weapon == -1 ) && m_isOpen ) {
			m_foldTime = 200;
			m_foldState = 2;
		} else if ( ( m_weapon == -1 ) && ( weapon != -1 ) && itemname ) {
			if ( !m_isOpen ) {
				m_foldTime = 200;
				m_foldState = 1;
				m_modelLoaded = false;
			} else {
				m_foldTime = 200;
				m_foldState = 2;
			}
		}

		m_weapon = weapon;
		if ( itemname ) {
			m_itemName = itemname;
		}
	}

	if ( m_foldState == 2 ) {
		if ( m_foldTime > 0 ) {
			m_foldTime -= cls.frametime;
			frac = m_foldTime / 200.0;
			m_animFrame = max( 0, frac * 50.0 ) + 50.0;
		} else {
			m_foldState = 0;
			m_isOpen = 0;
		}
	} else if ( m_foldState == 1 ) {
		if ( m_foldTime > 0 ) {
			m_foldTime -= cls.frametime;
			frac = m_foldTime / 200.0;
			m_animFrame = max( 0, frac * 50.0 );
		} else {
			m_foldState = 0;
			m_isOpen = 1;
		}
	}

	if ( !m_modelLoaded && ( m_animFrame < 50.0 ) ) {
		m_modelLoaded = true;
		if ( m_weapon != -1 ) {
			frame = m_animFrame;
			if ( shared && ( weapon == WEAPONBIND_DEMONDICE ) && shared->demonDice ) {
				str model( "models/hud_foldout_dice" );

				model += shared->demonDice;
				model += ".tik";
				setModelName( model.c_str() );
				m_diceValue = shared->demonDice;
			} else {
				setModelName( weaponBinds[weapon].model );
			}

			setAnim( "idle", 0, 0 );
			m_animFrame = frame;
		}
	}

	m_angles[PITCH] += sin( (float)( uii.realtime / 333.0 ) ) * 0.0;
	m_angles[YAW] += sin( (float)( uii.realtime / 333.0 ) );
	m_angles[ROLL] += sin( (float)( uii.realtime / 333.0 ) ) * 0.0;

	DrawModel( vec3_origin, m_angles, m_animname.c_str(), (int)m_animFrame, 30, 0.268f, NULL, NULL, 0 );
}

HUD_ItemFoldout::HUD_ItemFoldout() {
	m_foldTime = 0;
	m_itemIndex = 0;
	m_shown = true;
	m_foldState = 0;
	m_itemType = HUDITEM_NONE;
}

HUD_Watch::HUD_Watch() {
}

HUD_Riser::HUD_Riser() {
	m_targetValue = 100;
	m_lerpTime = 0;
	m_startValue = 0;
	m_currentValue = 0;
}

void AliceHud::Create( const UISize2D &size, const UColor &fgColor, const UColor &bgColor, float alpha ) {
	InitFrame( NULL, 0, 0, uii.vidWidth, uii.vidHeight, BORDER_NONE, "courier-14" );
	setBackgroundColor( bgColor, true );
	setForegroundColor( fgColor );
	setBackgroundAlpha( alpha );

	m_healthBack = new UIWidget3D;
	m_healthBack->InitFrame( this, 0, 0, uii.vidWidth, uii.vidHeight, BORDER_NONE, "courier-14" );
	m_healthBack->setName( "hud_health_back" );
	m_healthBack->setPos( -311.85f, -25 );
	m_healthBack->setSize( 640, 480 );
	m_healthBack->setScale( 2.45f );
	m_healthBack->setModelName( "models/hud_health_back.tik" );
	m_healthBack->setBackgroundAlpha( 0 );
	m_healthBack->setAnim( "idle", 0, 0 );

	m_healthRiser = new HUD_Riser;
	m_healthRiser->InitFrame( this, 0, 0, uii.vidWidth, uii.vidHeight, BORDER_NONE, "courier-14" );
	m_healthRiser->setName( "hud_health_riser" );
	m_healthRiser->setPos( -311.85f, -25 );
	m_healthRiser->setSize( 640, 480 );
	m_healthRiser->setScale( 2.45f );
	m_healthRiser->setModelName( "models/hud_health_riser.tik" );
	m_healthRiser->setBackgroundAlpha( 0 );
	m_healthRiser->setAnim( "idle", 0, 0 );
	m_healthRiser->setPlayerStat( STAT_HEALTH );
	m_healthRiser->setRange( 0, 100 );

	m_weaponFoldout = new HUD_WeaponFoldout;
	m_weaponFoldout->InitFrame( this, 0, 0, uii.vidWidth, uii.vidHeight, BORDER_NONE, "courier-14" );
	m_weaponFoldout->setName( "hud_weapon_foldout" );
	m_weaponFoldout->setPos( -258.6f, 182 );
	m_weaponFoldout->setSize( 640, 480 );
	m_weaponFoldout->setScale( 6 );
	m_weaponFoldout->setModelName( "models/hud_foldout_knife.tik" );
	m_weaponFoldout->setBackgroundAlpha( 0 );
	m_weaponFoldout->setAnim( "idle", 0, 0 );

	m_healthBar = new UIWidget3D;
	m_healthBar->InitFrame( this, 0, 0, uii.vidWidth, uii.vidHeight, BORDER_NONE, "courier-14" );
	m_healthBar->setName( "hud_health_bar" );
	m_healthBar->setPos( -311.85f, 42 );
	m_healthBar->setSize( 640, 480 );
	m_healthBar->setScale( 1.2f );
	m_healthBar->setModelName( "models/hud_health_bar.tik" );
	m_healthBar->setBackgroundAlpha( 0 );
	m_healthBar->setAnim( "idle", 0, 0 );

	m_itemFoldout = new HUD_ItemFoldout;
	m_itemFoldout->InitFrame( this, 0, 0, uii.vidWidth, uii.vidHeight, BORDER_NONE, "courier-14" );
	m_itemFoldout->setName( "hud_item_foldout" );
	m_itemFoldout->setPos( 258.6f, 182 );
	m_itemFoldout->setSize( 640, 480 );
	m_itemFoldout->setScale( 6 );
	m_itemFoldout->setModelName( "models/hud_itemfoldout.tik" );
	m_itemFoldout->setBackgroundAlpha( 0 );
	m_itemFoldout->setAnim( "idle", 0, 0 );

	m_manaBack = new UIWidget3D;
	m_manaBack->InitFrame( this, 0, 0, uii.vidWidth, uii.vidHeight, BORDER_NONE, "courier-14" );
	m_manaBack->setName( "hud_mana_back" );
	m_manaBack->setPos( 311.85f, -25 );
	m_manaBack->setSize( 640, 480 );
	m_manaBack->setScale( 2.45f );
	m_manaBack->setModelName( "models/hud_mana_back.tik" );
	m_manaBack->setBackgroundAlpha( 0 );
	m_manaBack->setAnim( "idle", 0, 0 );

	m_manaRiser = new HUD_Riser;
	m_manaRiser->InitFrame( this, 0, 0, uii.vidWidth, uii.vidHeight, BORDER_NONE, "courier-14" );
	m_manaRiser->setName( "hud_mana_riser" );
	m_manaRiser->setPos( 311.85f, -25 );
	m_manaRiser->setSize( 640, 480 );
	m_manaRiser->setScale( 2.45f );
	m_manaRiser->setModelName( "models/hud_mana_riser.tik" );
	m_manaRiser->setBackgroundAlpha( 0 );
	m_manaRiser->setAnim( "idle", 0, 0 );
	m_manaRiser->setPlayerStat( STAT_MANA );
	m_manaRiser->setRange( 0, 100 );

	m_manaBar = new UIWidget3D;
	m_manaBar->InitFrame( this, 0, 0, uii.vidWidth, uii.vidHeight, BORDER_NONE, "courier-14" );
	m_manaBar->setName( "hud_mana_bar" );
	m_manaBar->setPos( 311.85f, 42 );
	m_manaBar->setSize( 640, 480 );
	m_manaBar->setScale( 1.2f );
	m_manaBar->setModelName( "models/hud_mana_bar.tik" );
	m_manaBar->setBackgroundAlpha( 0 );
	m_manaBar->setAnim( "idle", 0, 0 );
}
