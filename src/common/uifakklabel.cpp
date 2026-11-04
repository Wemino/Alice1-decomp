#include "uifakklabel.h"
#include "uiwindowmanager.h"
#include "uiwidget3d.h"
#include "inventory.h"
#include "cl_ui.h"

extern "C" {
#include "client.h"
}

Event EV_Layout_PlayerStat( "playerstat", EV_DEFAULT, "i", "playerstatValue", "set playerstat for layout\n" );

Event EV_Layout_MaxPlayerStat( "maxplayerstat", EV_DEFAULT, "i", "maxPlayerstatValue", "set the playerstat that holds the max value for that stat.  Used for statbars\n" );

Event EV_Layout_ItemIndex
	(
	"itemstat",
	EV_DEFAULT,
	"i",
	"itemstatValue",
	"set itemstat for layout\n"
	);

Event EV_Layout_InventoryRenderModelIndex( "invmodelrender", EV_DEFAULT, "i", "handindex", "set the specified hand index to render a 3d model\n" );

Event EV_Layout_Statbar( "statbar", EV_DEFAULT, "s", "orientation", "make this label present the stat using a graphical bar" );

Event EV_Layout_StatbarTileShader
	(
	"statbar_tileshader",
	EV_DEFAULT,
	"s",
	"shader",
	"set the tile shader for this statbar"
	);

Event EV_Layout_StatbarTileShader_Flash( "statbar_tileshader_flash", EV_DEFAULT, "s", "shader", "set the flash tile shader for this statbar" );

Event EV_Layout_StatbarShader
	(
	"statbar_shader",
	EV_DEFAULT,
	"s",
	"shader",
	"set the shader for this statbar"
	);
Event EV_Layout_StatbarShader_Flash
	(
	"statbar_shader_flash",
	EV_DEFAULT,
	"s",
	"shader",
	"set the flash shader for this statbar"
	);

UIFakkLabel::UIFakkLabel() : m_playerStat( -1 ),
							 m_maxPlayerStat( -1 ),
							 m_itemIndex( -1 ),
							 m_renderModelIndex( -1 ),
							 m_statbarType( STATBAR_NONE ),
							 m_statbarMin( -1 ),
							 m_statbarMax( -1 ),
							 m_statbarMaterial( NULL ),
							 m_statbarFlashMaterial( NULL ) {
	m_item = NULL;
}

void UIFakkLabel::LayoutPlayerStat( Event *ev ) {
	m_playerStat = ev->GetInteger( 1 );
}

void UIFakkLabel::LayoutMaxPlayerStat( Event *ev ) {
	m_maxPlayerStat = ev->GetInteger( 1 );
}

void UIFakkLabel::LayoutStatbarTileShader( Event *ev ) {
	m_statbarMaterial = uWinMan.RegisterShader( ev->GetString( 1 ) );
	m_flags |= WF_TILESHADER;
}

void UIFakkLabel::LayoutStatbarShader( Event *ev ) {
	m_statbarMaterial = uWinMan.RegisterShader( ev->GetString( 1 ) );
}

void UIFakkLabel::LayoutStatbarTileShader_Flash( Event *ev ) {
	m_statbarFlashMaterial = uWinMan.RegisterShader( ev->GetString( 1 ) );
	m_flags |= WF_TILESHADER;
}

void UIFakkLabel::LayoutStatbarShader_Flash( Event *ev ) {
	m_statbarFlashMaterial = uWinMan.RegisterShader( ev->GetString( 1 ) );
}

void UIFakkLabel::LayoutStatbar( Event *ev ) {
	str orientation;

	orientation = ev->GetString( 1 );
	if ( ev->NumArgs() > 1 ) {
		m_statbarMin = ev->GetFloat( 2 );
		m_statbarMax = ev->GetFloat( 3 );
	}

	if ( !str::icmp( orientation.c_str(), "horizontal" ) ) {
		m_statbarType = STATBAR_HORIZONTAL;
	} else if ( !str::icmp( orientation.c_str(), "vertical" ) ) {
		m_statbarType = STATBAR_VERTICAL;
	} else {
		warning( "UIFakkLabel::LayoutPlayerStat", "Invalid statbar orientation: \"%s\"", orientation.c_str() );
	}
}

void UIFakkLabel::LayoutItemIndex( Event *ev ) {
	m_itemIndex = ev->GetInteger( 1 );
}

void UIFakkLabel::InventoryRenderModelIndex( Event *ev ) {
	m_renderModelIndex = ev->GetInteger( 1 );
}

void UIFakkLabel::Draw( void ) {
	if ( m_playerStat == -1 && m_itemIndex == -1 && m_renderModelIndex == -1 ) {
		UILabel::Draw();
	} else if ( m_playerStat != -1 ) {
		float stat;
		float fraction;
		float range;

		stat = cl.snap.ps.stats[m_playerStat];
		if ( m_statbarType ) {
			if ( m_maxPlayerStat >= 0 ) {
				fraction = stat / cl.snap.ps.stats[m_maxPlayerStat];
			} else {
				range = m_statbarMax - m_statbarMin;
				fraction = stat / range;
			}

			if ( fraction > 1.0f ) {
				fraction = 1.0f;
			} else if ( fraction < 0.0f ) {
				fraction = 0.0f;
			}

			DrawStatbar( fraction );
		} else {
			m_font->setColor( m_foregroundColor );
			m_font->PrintJustified( getClientFrame(), JUSTIFY_CENTER, JUSTIFY_VCENTER, va( "%d", (int)stat ), 0, 0, 0, 1.0f, 1.0f );
		}
	} else if ( m_itemIndex != -1 ) {
		if ( m_itemIndex >= 0 ) {
			m_font->setColor( m_foregroundColor );
			m_font->PrintJustified( getClientFrame(), JUSTIFY_CENTER, JUSTIFY_VCENTER, va( "%s", CL_ConfigString( cl.snap.ps.activeItems[m_itemIndex] + CS_ITEMS ) ), 0, 0, 0, 1.0f, 1.0f );
		}
	} else if ( m_renderModelIndex != -1 ) {
		if ( cls.realtime % 1000 > 500 ) {
			m_item = CL_GetInvItemByName( &client_inv, CL_ConfigString( cl.snap.ps.activeItems[m_renderModelIndex] + CS_ITEMS ) );
		}

		if ( m_item ) {
			int   hmodel;
			vec3_t angles;
			vec3_t mins;
			vec3_t maxs;
			vec3_t origin;
			float size;
			float t;

			hmodel = re.RegisterModel( m_item->hudProps.model.c_str() );
			angles[0] = m_item->hudProps.angles[0];
			angles[1] = m_item->hudProps.angles[1];
			angles[2] = m_item->hudProps.angles[2];
			switch ( m_item->hudProps.move ) {
			case INV_MOVE_BOB:
				t = uii.realtime / 333.0;
				t = sin( (double)t );
				angles[0] = m_item->hudProps.angleDeltas[0] * t + angles[0];
				angles[1] = m_item->hudProps.angleDeltas[1] * t + angles[1];
				angles[2] = t * m_item->hudProps.angleDeltas[2] + angles[2];
				break;

			case INV_MOVE_SPIN:
				angles[0] = m_item->hudProps.angleDeltas[0] * ( uii.realtime / 333.0 ) + angles[0];
				angles[1] = m_item->hudProps.angleDeltas[1] * ( uii.realtime / 333.0 ) + angles[1];
				angles[2] = ( uii.realtime / 333.0 ) * m_item->hudProps.angleDeltas[2] + angles[2];
				break;
			}

			re.ModelBounds( hmodel, mins, maxs );
			origin[2] = ( mins[2] + maxs[2] ) * -0.5;
			origin[1] = ( mins[1] + maxs[1] ) * 0.5;
			size = max( maxs[1] - mins[1], maxs[2] - mins[2] );
			size = max( size, maxs[0] - mins[0] );
			origin[0] = 0.5 * m_item->hudProps.scale * size / 0.268f;
			CL_Draw3DModel( m_screenFrame.pos.x, m_screenFrame.pos.y, m_screenFrame.size.width, m_screenFrame.size.height,
				hmodel, origin, m_item->hudProps.rotateOffset, m_item->hudProps.offset, angles, "", 0, NULL, NULL, 0.0f, 1.0f, 30.0f );
			set2D();
		}
	}
}

CLASS_DECLARATION( UILabel, UIFakkLabel, NULL ) {
	{ &EV_Layout_PlayerStat, &UIFakkLabel::LayoutPlayerStat },
	{ &EV_Layout_MaxPlayerStat, &UIFakkLabel::LayoutMaxPlayerStat },
	{ &EV_Layout_ItemIndex, &UIFakkLabel::LayoutItemIndex },
	{ &EV_Layout_InventoryRenderModelIndex, &UIFakkLabel::InventoryRenderModelIndex },
	{ &EV_Layout_Statbar, &UIFakkLabel::LayoutStatbar },
	{ &EV_Layout_StatbarTileShader, &UIFakkLabel::LayoutStatbarTileShader },
	{ &EV_Layout_StatbarShader, &UIFakkLabel::LayoutStatbarShader },
	{ &EV_Layout_StatbarTileShader_Flash, &UIFakkLabel::LayoutStatbarTileShader_Flash },
	{ &EV_Layout_StatbarShader_Flash, &UIFakkLabel::LayoutStatbarShader_Flash },
	{ NULL, NULL }
};
void UIFakkLabel::DrawStatbar( float fraction ) {
	float  color[4];
	float  elapsed;
	float  blend;
	double inv;

	color[0] = 1;
	color[1] = 1;
	color[2] = 1;
	color[3] = 1;

	if ( fraction != 0 ) {
		if ( fraction != m_lastFraction ) {
			m_fractionChangeTime = uii.realtime;
		}

		m_lastFraction = fraction;
		elapsed = uii.realtime - m_fractionChangeTime;
		blend = 1.0 - elapsed / 750.0;
		if ( blend < 0 ) {
			blend = 0;
		} else if ( blend > 1.0 ) {
			blend = 1.0;
		}

		color[0] = color[1] = color[2] = color[3] = blend;
		if ( m_statbarMaterial ) {
			if ( m_flags & WF_TILESHADER ) {
				switch ( m_statbarType ) {
				case STATBAR_HORIZONTAL:
					re.DrawTilePic( 0, 0, fraction * m_frame.size.width, m_frame.size.height, m_statbarMaterial->hMat );
					if ( blend != 0 && m_statbarFlashMaterial ) {
						re.SetColor( color );
						re.DrawTilePic( 0, 0, m_frame.size.width * fraction, m_frame.size.height, m_statbarFlashMaterial->hMat );
					}
					break;

				case STATBAR_VERTICAL:
					inv = 1.0 - fraction;
					re.DrawTilePic( 0, inv * m_frame.size.height, m_frame.size.width, m_frame.size.height, m_statbarMaterial->hMat );
					if ( blend != 0 && m_statbarFlashMaterial ) {
						re.SetColor( color );
						re.DrawTilePic( 0, m_frame.size.height * inv, m_frame.size.width, m_frame.size.height, m_statbarFlashMaterial->hMat );
					}
					break;
				}
			} else {
				switch ( m_statbarType ) {
				case STATBAR_HORIZONTAL:
					re.DrawStretchPic( 0, 0, fraction * m_frame.size.width, m_frame.size.height, 0, 0, 1.0, 1.0, m_statbarMaterial->hMat );
					if ( blend != 0 && m_statbarFlashMaterial ) {
						re.SetColor( color );
						re.DrawStretchPic( 0, 0, m_frame.size.width * fraction, m_frame.size.height, 0, 0, 1.0, 1.0, m_statbarFlashMaterial->hMat );
					}
					break;

				case STATBAR_VERTICAL:
					re.DrawStretchPic( 0, fraction * m_frame.size.height, m_frame.size.width, m_frame.size.height, 0, 0, 1.0, 1.0, m_statbarMaterial->hMat );
					if ( blend != 0 && m_statbarFlashMaterial ) {
						re.SetColor( color );
						re.DrawStretchPic( 0, m_frame.size.height * fraction, m_frame.size.width, m_frame.size.height, 0, 0, 1.0, 1.0, m_statbarFlashMaterial->hMat );
					}
					break;
				}
			}
		} else {
			DrawBox( 0, 0, fraction * m_frame.size.width, m_frame.size.height, m_foregroundColor, 1.0 );
		}
	}
}

