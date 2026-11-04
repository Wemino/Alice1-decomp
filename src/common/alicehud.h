#ifndef __ALICEHUD_H__
#define __ALICEHUD_H__

#include "uiwidget3d.h"

#define HUDITEM_NONE	0
#define HUDITEM_WATCH	1
#define HUDITEM_RAGEBOX	2
#define HUDITEM_TEA		3
#define HUDITEM_GLASS	4

class HUD_Watch : public UIWidget3D {
public:
	HUD_Watch();

	virtual void Draw( void );
};

class HUD_Riser : public UIWidget3D {
protected:
	int m_targetValue;
	int m_lerpTime;
	int m_startValue;
	int m_currentValue;

public:
	HUD_Riser();

	virtual void Draw( void );
};

class HUD_ItemFoldout : public UIWidget3D {
protected:
	int  m_foldTime;
	int  m_itemIndex;
	bool m_shown;
	int  m_foldState;
	int  m_itemType;
	int  m_maxValue;

public:
	HUD_ItemFoldout();

	virtual void Draw( void );
};

class HUD_WeaponFoldout : public UIWidget3D {
protected:
	int  m_foldTime;
	int  m_weapon;
	str  m_itemName;
	bool m_modelLoaded;
	int  m_isOpen;
	int  m_foldState;
	int  m_diceValue;

public:
	HUD_WeaponFoldout();

	virtual void Draw( void );
};

class AliceHud : public UIWidget {
public:
	CLASS_PROTOTYPE( AliceHud );
	UIWidget3D *m_healthBar;
	UIWidget3D *m_weaponFoldout;
	UIWidget3D *m_healthRiser;
	UIWidget3D *m_healthBack;
	UIWidget3D *m_manaBar;
	UIWidget3D *m_manaRiser;
	UIWidget3D *m_manaBack;
	UIWidget3D *m_watch;
	UIWidget3D *m_itemFoldout;
	UIWidget3D *m_slots[4];

	virtual void Draw( void );

	AliceHud();
	void Create( const UISize2D &size, const UColor &fgColor, const UColor &bgColor, float alpha );
};

#endif
