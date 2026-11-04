#ifndef __UIFAKKLABEL_H__
#define __UIFAKKLABEL_H__

#include "uilabel.h"

class inventory_item_t;

#define STATBAR_NONE		0
#define STATBAR_HORIZONTAL	1
#define STATBAR_VERTICAL	2

class UIFakkLabel : public UILabel {
public:
	UIFakkLabel();
	CLASS_PROTOTYPE( UIFakkLabel );

	virtual void Draw( void );

	SafePtr<inventory_item_t> m_item;
	int                       m_playerStat;
	int                       m_maxPlayerStat;
	int                       m_itemIndex;
	int                       m_renderModelIndex;
	int                       m_statbarType;
	float                     m_statbarMin;
	float                     m_statbarMax;
	float                     m_lastFraction;
	float                     m_fractionChangeTime;
	UIReggedMaterial         *m_statbarMaterial;
	UIReggedMaterial         *m_statbarFlashMaterial;

	void LayoutPlayerStat( Event *ev );
	void LayoutMaxPlayerStat( Event *ev );
	void LayoutItemIndex( Event *ev );
	void InventoryRenderModelIndex( Event *ev );
	void LayoutStatbar( Event *ev );
	void LayoutStatbarShader( Event *ev );
	void LayoutStatbarTileShader( Event *ev );
	void LayoutStatbarShader_Flash( Event *ev );
	void LayoutStatbarTileShader_Flash( Event *ev );
	void DrawStatbar( float fraction );
};

#endif
