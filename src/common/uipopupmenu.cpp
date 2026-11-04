#include "uipopupmenu.h"
#include "uiwidget3d.h"

static char *menu_font = "courier-14";

void UIPopupMenu::MouseMoved( Event *ev ) {
	uipopup_describe *desc;

	desc = getDescribeFromPoint( MouseEventToClientPoint( ev ) );
	if ( desc ) {
		setSelection( m_describe->IndexOfObject( desc ) );
	} else {
		setSelection( -1 );
	}
}

void UIPopupMenu::MouseExited( Event *ev ) {
	MouseMoved( ev );
}

void UIPopupMenu::setNextSelection( void ) {
	int next;

	if ( m_describe->ObjectAt( 1 )->m_title.c_str() ) {
		if ( m_selection == -1 ) {
			setSelection( 0 );
			return;
		}

		next = m_selection + 1;
		if ( !m_describe->ObjectAt( next )->m_title.c_str() ) {
			next = 0;
		}

		setSelection( next );
	}
}

void UIPopupMenu::setPrevSelection( void ) {
	int prev;

	if ( m_describe->ObjectAt( 1 )->m_title.c_str() ) {
		if ( m_selection == -1 ) {
			setSelection( 0 );
			return;
		}

		prev = m_selection - 1;
		if ( prev == -1 ) {
			prev = 0;
			while ( m_describe->ObjectAt( prev )->m_title.c_str() ) {
				prev++;
			}

			prev--;
		}

		setSelection( prev );
	}
}

CLASS_DECLARATION( UIWidget, UIPopupMenu, NULL ) {
	{ &W_LeftMouseUp, &UIPopupMenu::MouseReleased },
	{ &W_MouseMoved, &UIPopupMenu::MouseMoved },
	{ &W_MouseExited, &UIPopupMenu::MouseExited },
	{ NULL, NULL }
};
UIPopupMenu::UIPopupMenu() : m_selection( -1 ),
							 m_listener( 0 ),
							 m_parentMenu( NULL ),
							 m_submenuIndex( -1 ),
							 m_marlett( "marlett" ),
							 m_dismissOnSelect( true ),
							 m_highlightFgColor( 0, 0, 0, 1 ),
							 m_highlightBgColor( 0, 0, 0, 1 ) {
	m_highlightBgColor = UBlue;
	m_highlightBgColor = UWhite;
}

UIPopupMenu::~UIPopupMenu() {
	if ( m_parentMenu ) {
		m_parentMenu->m_submenuIndex = -1;
	}

	if ( m_submenuIndex != -1 ) {
		m_submenu->m_parentMenu = NULL;
		delete m_submenu;
	}
}

void UIPopupMenu::Dismiss( void ) {
	UIPopupMenu *menu;

	menu = this;
	while ( menu->m_parentMenu ) {
		menu = menu->m_parentMenu;
	}

	delete menu;
}


float UIPopupMenu::getDescribeHeight( uipopup_describe *item ) {
	if ( item->m_type == UIP_SEPARATOR ) {
		return 8.0f;
	}

	return m_font->getHeight();
}

float UIPopupMenu::getDescribeWidth( uipopup_describe *item ) {
	return m_font->getWidth( item->m_title.c_str(), -1 );
}

void UIPopupMenu::Create( Container<uipopup_describe *> *describe, Listener *target, UIRect2D *rect, int dropDown, float width ) {
	int               i;
	uipopup_describe *item;
	UISize2D          size( 0, 0 );
	UIPoint2D         pt;
	float             xy[2];

	m_describe = describe;
	m_listener = target;
	setFont( menu_font );
	if ( m_describe && m_listener ) {
		for ( i = 1; i <= m_describe->NumObjects(); i++ ) {
			item = m_describe->ObjectAt( i );
			size.height += getDescribeHeight( item );
			if ( item->m_type != UIP_SEPARATOR ) {
				float itemwidth = getDescribeWidth( item );
				if ( itemwidth > size.width ) {
					size.width = itemwidth;
				}
			}
		}

		if ( width != -1.0f ) {
			size.width = width;
		}

		if ( size.width != 0 && size.height != 0 ) {
			size.width += 24.0;
			size.height += 8.0;
			if ( !dropDown ) {
				pt = rect->getUpperRight();
			} else {
				pt = rect->getLowerLeft();
			}

			if ( size.width + pt.x > uii.vidWidth ) {
				if ( !dropDown ) {
					pt = rect->getUpperLeft();
				} else {
					pt = rect->getLowerRight();
				}

				if ( pt.x >= size.width ) {
					xy[0] = pt.x - size.width;
				} else {
					xy[0] = uii.vidWidth - size.width;
					if ( xy[0] < 0 ) {
						xy[0] = 0;
					}
				}
			} else {
				xy[0] = pt.x;
			}

			if ( size.height + pt.y > uii.vidHeight ) {
				if ( !dropDown ) {
					pt.y = rect->pos.y + rect->size.height;
				} else {
					pt.y = rect->pos.y;
				}

				if ( pt.y >= size.height ) {
					xy[1] = pt.y - size.height;
				} else {
					xy[1] = uii.vidHeight - size.height;
					if ( xy[1] < 0 ) {
						xy[1] = 0;
					}
				}
			} else {
				xy[1] = pt.y;
			}

			InitFrame( NULL, xy[0], xy[1], size.width, size.height, BORDER_3D, menu_font );
		}
	}
}

void UIPopupMenu::Draw( void ) {
	float             y;
	int               i;
	uipopup_describe *item;

	y = 4.0f;
	for ( i = 1; i <= m_describe->NumObjects(); i++ ) {
		item = m_describe->ObjectAt( i );
		if ( item->m_type != UIP_SEPARATOR ) {
			m_font->setColor( m_foregroundColor );
			m_marlett.setColor( m_foregroundColor );
			if ( i == m_submenuIndex || i == m_selection ) {
				DrawBox( 2.0f, y, m_frame.size.width - 4.0, m_font->getHeight(), m_highlightBgColor, m_screenAlpha );
				m_font->setColor( m_highlightFgColor );
				m_marlett.setColor( m_highlightFgColor );
			}

			Print( m_font, 4.0f, y, item->m_title.c_str(), -1, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f );
			if ( item->m_type == UIP_SUBMENU ) {
				UIRect2D rect( 0.0f, y, m_frame.size.width - 4.0, getDescribeHeight( item ) );
				m_marlett.PrintJustified( rect, JUSTIFY_RIGHT, JUSTIFY_VCENTER, "4", 0.0f, 0.0f, 0.0f, 1.0f, 1.0f );
			}
		} else {
			DrawBox( 8.0f, y + 4.0, m_frame.size.width - 16.0, 1.0f, m_foregroundColor, 1.0f );
		}

		y += getDescribeHeight( item );
	}
}

void UIPopupMenu::MouseReleased( Event *ev ) {
	uipopup_describe *item;
	Listener         *target;

	MouseEventToClientPoint( ev );
	if ( m_selection != -1 ) {
		if ( m_selection <= m_describe->NumObjects() ) {
			item = m_describe->ObjectAt( m_selection );
			if ( item ) {
				if ( item->m_type != UIP_SEPARATOR && item->m_type != UIP_SUBMENU ) {
					target = m_listener;
					if ( m_dismissOnSelect ) {
						Dismiss();
					}

					switch ( item->m_type ) {
					case UIP_EVENT:
						target->ProcessEvent( *(Event *)item->m_data );
						break;

					case UIP_EVENT_STRING:
						target->ProcessEvent( new Event( (const char *)item->m_data ) );
						break;

					case UIP_CMD:
					case UIP_CVAR:
						uii.Cbuf_AddText( (const char *)item->m_data );
						break;
					}
				}
			}
		}
	}
}

uipopup_describe *UIPopupMenu::getDescribeFromPoint( const UIPoint2D &pos ) {
	float             top;
	float             height;
	float             next;
	int               i;
	uipopup_describe *desc;

	top = 4.0f;
	if ( pos.y < 4.0f || pos.x < 2.0f || pos.x >= (float)( m_frame.size.width - 2.0 ) ) {
		return NULL;
	}

	desc = NULL;
	for ( i = 1; i <= m_describe->NumObjects(); i++ ) {
		desc = m_describe->ObjectAt( i );
		height = getDescribeHeight( desc );
		if ( pos.y >= top ) {
			next = top + height;
			if ( pos.y < next ) {
				break;
			}
		}

		top += height;
	}

	if ( !desc || !desc->m_title.c_str() ) {
		return NULL;
	}

	return desc;
}

void UIPopupMenu::MakeSubMenu( void ) {
	UIRect2D rect;
	int      i;

	rect.pos.y = 0;
	for ( i = 1; i <= m_submenuIndex; i++ ) {
		rect.pos.y += getDescribeHeight( m_describe->ObjectAt( i ) );
	}

	rect.pos.x = 20.0f;
	rect.size.height = getDescribeHeight( m_describe->ObjectAt( m_submenuIndex ) ) + 8.0;
	rect.size.width = m_frame.size.width - 40.0;
	if ( rect.size.width < 0.0 ) {
		rect.pos.x = 20.0 - rect.size.width * 0.5;
		rect.size.width = 0.0;
	}

	rect.pos.x = m_screenFrame.pos.x + rect.pos.x;
	rect.pos.y = m_screenFrame.pos.y + rect.pos.y;
	m_submenu = new UIPopupMenu;
	m_submenu->Create( (Container<uipopup_describe *> *)m_describe->ObjectAt( m_submenuIndex )->m_data, m_listener, &rect, 0, -1.0f );
	m_submenu->setParentMenu( this );
}

uipopup_describe *UIPopupMenu::getSelectedDescribe( void ) {
	if ( m_selection == -1 ) {
		return NULL;
	}

	return m_describe->ObjectAt( m_selection );
}

int UI_PopupTypeStringToInt( str type ) {
	if ( strcmp( type.c_str(), "event_string" ) == 0 ) {
		return UIP_EVENT_STRING;
	} else if ( strcmp( type.c_str(), "command" ) == 0 ) {
		return UIP_CMD;
	} else if ( strcmp( type.c_str(), "cvar" ) == 0 ) {
		return UIP_CVAR;
	} else if ( strcmp( type.c_str(), "separator" ) == 0 ) {
		return UIP_SEPARATOR;
	} else {
		return UIP_NONE;
	}
}

void UIPopupMenu::Create( Container<uipopup_describe *> *describe, Listener *target, const UIPoint2D &pos ) {
	UIRect2D rect( pos, UISize2D( 0, 0 ) );

	Create( describe, target, &rect, 0, -1.0f );
}

void UIPopupMenu::setSelection( int sel ) {
	int               sub = -1;
	uipopup_describe *item;

	int n = m_describe->NumObjects();
	m_selection = sel;
	if ( sel > n ) {
		m_selection = n;
	}

	if ( sel <= m_describe->NumObjects() ) {
		if ( sel != -1 ) {
			item = m_describe->ObjectAt( sel );
			if ( item && item->m_type == UIP_SUBMENU ) {
				sub = sel;
			}
		}

		if ( sub != m_submenuIndex ) {
			if ( sub == -1 ) {
				if ( m_submenu ) {
					delete m_submenu;
				}

				m_submenuIndex = -1;
			} else {
				if ( m_submenuIndex != -1 ) {
					if ( m_submenu ) {
						delete m_submenu;
					}
				}

				m_submenuIndex = sub;
				MakeSubMenu();
			}
		}
	}
}
