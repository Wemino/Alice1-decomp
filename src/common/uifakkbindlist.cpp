#include "uibindbutton.h"
#include "keycodes.h"
#include "cl_uibind.h"
#include "uiwindowmanager.h"
#include "uiwidget3d.h"
#include "uivertscroll.h"

Event EV_UIFakkBindList_Filename( "filename", EV_DEFAULT, "s", "filename", "Filename that holds bind definitions" );

void UIFakkBindList::SetAnimState( void ) {
	bind_item_t *item;

	item = m_bind->binds.ObjectAt( m_activeRow + 1 );
	if ( item->anim.length() ) {
		m_alice3D->setAnim( item->anim.c_str(), item->animFlag, item->animValue );
	}
}

int UIFakkBindList::KeyEvent( int key, int time ) {
	UIWidget     *widget;
	UIBindButton *button;
	int           top;
	int           num;
	int           row;

	if ( key == K_ENTER ) {
		widget = m_bindWidgets.ObjectAt( m_activeColumn + 2 * m_activeRow );
		if ( widget->isSubclassOf( UIBindButton ) ) {
			button = (UIBindButton *)widget;
		} else {
			if ( !widget->isSubclassOf( UIFakkBindListLabel ) || !( (UIFakkBindListLabel *)widget )->getBindButton() ) {
				return 1;
			}

			button = ( (UIFakkBindListLabel *)widget )->getBindButton();
		}

		button->Pressed();
		uii.StartLocalSound( m_bind->activesound.c_str() );
		return 1;
	}

	if ( key == K_BACKSPACE || key == K_DEL ) {
		widget = m_bindWidgets.ObjectAt( 2 + 2 * m_activeRow );
		if ( !widget->isSubclassOf( UIBindButton ) ) {
			return 1;
		}

		( (UIBindButton *)widget )->Clear();
		uii.StartLocalSound( m_bind->activesound.c_str() );
		return 1;
	}

	if ( key == K_MWHEELUP ) {
		m_vertScroll->AttemptScrollTo( m_vertScroll->m_topItem - 1 );
		if ( m_activeRow >= m_vertScroll->m_topItem + m_vertScroll->m_pageHeight ) {
			m_activeRow = m_vertScroll->m_topItem + m_vertScroll->m_pageHeight - 1;
		}

		uii.StartLocalSound( m_bind->changesound.c_str() );
		return 1;
	}

	if ( key == K_MWHEELDOWN ) {
		m_vertScroll->AttemptScrollTo( m_vertScroll->m_topItem + 1 );
		if ( m_activeRow < m_vertScroll->m_topItem ) {
			m_activeRow = m_vertScroll->m_topItem;
		}

		uii.StartLocalSound( m_bind->changesound.c_str() );
		return 1;
	}

	if ( key == K_RIGHTARROW ) {
		m_activeColumn++;
		m_activeColumn = ( m_activeColumn > 2 ) ? 2 : m_activeColumn;

		uii.StartLocalSound( m_bind->changesound.c_str() );
		return 1;
	}

	if ( key == K_LEFTARROW ) {
		m_activeColumn--;
		m_activeColumn = ( m_activeColumn < 1 ) ? 1 : m_activeColumn;

		uii.StartLocalSound( m_bind->changesound.c_str() );
		return 1;
	}

	if ( key == K_UPARROW ) {
		row = m_activeRow;
		if ( row == 0 ) {
			return 0;
		}

		top = m_vertScroll->m_topItem;
		if ( row == top ) {
			m_vertScroll->AttemptScrollTo( top - 1 );
			m_activeRow = m_vertScroll->m_topItem;
		} else {
			m_activeRow = row - 1;
		}

		uii.StartLocalSound( m_bind->changesound.c_str() );
		return 1;
	}

	if ( key == K_DOWNARROW ) {
		row = m_activeRow;
		if ( row + 1 >= m_vertScroll->m_numItems ) {
			return 0;
		}

		top = m_vertScroll->m_topItem;
		num = m_vertScroll->m_pageHeight;
		if ( row - top + 1 >= num ) {
			if ( m_vertScroll->AttemptScrollTo( row - num + 2 ) ) {
				m_activeRow++;
			}

			return 1;
		}

		if ( row == top + num ) {
			m_vertScroll->AttemptScrollTo( top + 1 );
			m_activeRow = m_vertScroll->m_pageHeight + m_vertScroll->m_topItem;
		} else {
			m_activeRow = row + 1;
		}

		uii.StartLocalSound( m_bind->changesound.c_str() );
		return 1;
	}

	return 0;
}

void UIFakkBindList::Highlight( UIWidget *label ) {
	int row;
	int col;

	for ( row = 0; row < m_bind->binds.NumObjects(); row++ ) {
		for ( col = 1; col <= 2; col++ ) {
			if ( m_bindWidgets.ObjectAt( col + row * 2 ) == label ) {
				m_activeRow = row;
				m_activeColumn = col;
			}
		}
	}

	uii.StartLocalSound( m_bind->changesound.c_str() );
}

int UIFakkBindList::SetActiveRow( UIWidget *label ) {
	int row;
	int col;
	int num;
	int found[2];
	int sameRow;
	int sameCol;

	num = 0;
	found[0] = -1;
	found[1] = -1;
	for ( row = 0; row < m_bind->binds.NumObjects(); row++ ) {
		for ( col = 1; col <= 2; col++ ) {
			if ( m_bindWidgets.ObjectAt( col + row * 2 ) == label ) {
				found[0] = num;
				found[1] = col;
				m_bind->binds.ObjectAt( row + 1 );
			}
		}

		num++;
	}

	sameRow = found[0] == m_activeRow;
	sameCol = found[1] == m_activeColumn;
	if ( found[0] != -1 ) {
		m_activeRow = found[0];
	}

	if ( found[1] != -1 ) {
		m_activeColumn = found[1];
	}

	return sameRow && sameCol;
}

void UIFakkBindList::Draw( void ) {
	int       row;
	int       col;
	int       top;
	UIWidget *widget;
	UIWidget *pressed;

	if ( m_bind ) {
		top = m_vertScroll->m_topItem;

		if ( m_pressKeyLabel ) {
			m_pressKeyLabel->setShow( false );
		}

		if ( m_animRow != m_activeRow ) {
			m_animTimer = 0;
			m_animRow = m_activeRow;
		}

		if ( m_animTimer != -1 ) {
			if ( m_animTimer < 200 ) {
				m_animTimer += uii.GetFrameTime();
			} else {
				SetAnimState();
				m_animTimer = -1;
			}
		}

		pressed = uWinMan.m_bindactive;
		if ( pressed ) {
			for ( row = 0; row < m_bind->binds.NumObjects(); row++ ) {
				for ( col = 1; col <= 2; col++ ) {
					if ( m_bindWidgets.ObjectAt( col + 2 * row ) == pressed ) {
						m_activeRow = row;
						m_activeColumn = col;
						DrawPressKey( pressed->getFrame() );
					}
				}
			}
		}

		for ( row = 0; row < m_bind->binds.NumObjects(); row++ ) {
			if ( m_activeRow == row ) {
				for ( col = 1; col <= 2; col++ ) {
					widget = m_bindWidgets.ObjectAt( col + 2 * m_activeRow );
					widget->setForegroundColor( m_bind->highlightfgcolor );
					widget->setBackgroundColor( m_bind->highlightbgcolor, true );

					if ( m_activeColumn == col ) {
						if ( uWinMan.m_bindactive ) {
							widget->setForegroundColor( m_bind->activefgcolor );
							widget->setBackgroundColor( m_bind->activebgcolor, true );
							UBorderColor border( m_bind->activebordercolor );
							widget->setBorderColor( border );
						} else {
							widget->setForegroundColor( m_bind->selectfgcolor );
							widget->setBackgroundColor( m_bind->selectbgcolor, true );
						}
					} else {
						UBorderColor border( m_bind->inactivebgcolor );
						widget->setBorderColor( border );
					}
				}
			}

			for ( col = 1; col <= 2; col++ ) {
				widget = m_bindWidgets.ObjectAt( col + 2 * row );
				UIRect2D frame = widget->getFrame();

				if ( m_activeRow != row ) {
					widget->setForegroundColor( m_bind->inactivefgcolor );
					widget->setBackgroundColor( m_bind->inactivebgcolor, true );
				}

				if ( row >= top ) {
					frame.pos.y = ( row - top ) * m_bind->commandheight;
					frame.pos.y += m_bind->commandheight;
					widget->setShow( true );
				} else {
					widget->setShow( false );
				}

				if ( frame.pos.y >= getSize().height ) {
					widget->setShow( false );
				}

				widget->setFrame( frame );
			}
		}
	}
}

CLASS_DECLARATION( UIWidget, UIFakkBindList, NULL ) {
	{ &EV_UIFakkBindList_Filename, &UIFakkBindList::Filename },
	{ NULL, NULL }
};
void UIFakkBindList::FrameInitialized( void ) {
}

void UIFakkBindList::DrawPressKey( UIRect2D rect ) {
	float width;
	float height;

	if ( m_pressKeyMaterial ) {
		width = uii.GetShaderWidth( m_pressKeyMaterial->hMat );
		height = uii.GetShaderHeight( m_pressKeyMaterial->hMat );
		m_pressKeyLabel->setFrame( UIRect2D( ( 640 - width ) * 0.5f, 0.5f * ( 480 - height ), width, height ) );
		m_pressKeyLabel->setShow( true );
		m_pressKeyLabel->BringToFrontPropogated();
	}
}


CLASS_DECLARATION( UILabel, UIFakkBindListLabel, NULL ) {
	{ &W_LeftMouseDown, &UIFakkBindListLabel::Pressed },
	{ &W_MouseEntered, &UIFakkBindListLabel::MouseEntered },
	{ NULL, NULL }
};
UIFakkBindListLabel::UIFakkBindListLabel() {
	m_bindList = NULL;
	m_bindButton = NULL;
}

UIFakkBindListLabel::UIFakkBindListLabel( UIFakkBindList *list ) {
	m_bindList = list;
}


UIFakkBindList::~UIFakkBindList() {
	m_dying = true;
	delete m_bind;
}

UIFakkBindList::UIFakkBindList() {
	m_vertScroll = new UIVertScroll;
	m_bind = NULL;
	m_widgetsCreated = false;
	AllowActivate( true );
	m_activeRow = 0;
	m_activeColumn = 1;
	m_pressKeyLabel = NULL;
	m_pressKeyMaterial = uWinMan.RegisterShader( "ui/control/press_any_key.tga" );
	m_animTimer = -1;
	m_animRow = -1;
}

void UIFakkBindList::CreateBindWidgets( void ) {
	UILabel             *label;
	UIFakkBindListLabel *row;
	UIBindButton        *button;
	bind_item_t         *item;
	int                  i;
	UIWidget            *w;

	if ( !m_widgetsCreated ) {
		if ( m_bind ) {
			label = new UILabel;
			label->InitFrame( this, 0, 0, m_bind->commandwidth, m_bind->commandheight, BORDER_3D, "courier-14" );
			m_alice3D = (UIWidget3D *)findSibling( "alice3d" );
			if ( m_alice3D ) {
				m_alice3D->setPos( 0, 0 );
				m_alice3D->setSize( 640, 480 );
				m_alice3D->setScale( 0.5f );
				m_alice3D->setModelName( "models/alice.tik" );
				m_alice3D->setBackgroundAlpha( 0 );
				m_alice3D->setAnim( "idle_base_01", false, 0 );
			}

			label->setName( m_bind->headers[0] );
			label->setTitle( m_bind->headers[0] );
			label->setForegroundColor( m_bind->titlefgcolor );
			label->setBackgroundColor( m_bind->titlebgcolor, true );

			label = new UILabel;
			label->InitFrame( this, m_bind->commandwidth, 0, m_bind->primarykeywidth, m_bind->commandheight, BORDER_3D, "courier-14" );
			label->setName( m_bind->headers[1] );
			label->setTitle( m_bind->headers[1] );
			label->setForegroundColor( m_bind->titlefgcolor );
			label->setBackgroundColor( m_bind->titlebgcolor, true );

			for ( i = 1; i <= m_bind->binds.NumObjects(); i++ ) {
				row = new UIFakkBindListLabel( this );
				item = m_bind->binds.ObjectAt( i );
				row->InitFrame( this, 0, i * m_bind->commandheight, m_bind->commandwidth + m_bind->primarykeywidth, m_bind->commandheight, BORDER_NONE, "asrafel" );
				row->setFontJustify( "left", "center" );
				row->setFontSpacing( 0.15f, 0 );
				row->setFontScale( 0.9f );
				row->setName( item->name );
				row->setForegroundColor( m_bind->inactivefgcolor );
				row->setBackgroundColor( m_bind->inactivebgcolor, true );
				row->setTitle( item->name );
				w = row;
				m_bindWidgets.AddObject( w );

				button = new UIBindButton( m_bind->entersound, m_bind->activesound );
				button->SetCommand( item->command );
				button->InitFrame( this, m_bind->commandwidth, m_bind->commandheight * i, m_bind->primarykeywidth, m_bind->primarykeyheight, BORDER_NONE, "asrafel" );
				button->setFontJustify( "center", "center" );
				button->setForegroundColor( m_bind->inactivefgcolor );
				button->setBackgroundColor( m_bind->inactivebgcolor, true );
				button->setFontScale( 0.85f );
				w = button;
				m_bindWidgets.AddObject( w );
				row->setBindButton( button );
			}

			m_pressKeyLabel = new UILabel;
			m_pressKeyLabel->m_material = m_pressKeyMaterial;
			m_pressKeyLabel->InitFrame( NULL, 0, 0, 100, 100, BORDER_NONE, "courier-14" );
			m_pressKeyLabel->setShow( false );
		}
	}
}

void UIFakkBindList::Filename( Event *ev ) {
	UColor color( 0.0, 0.0, 0.0, 1.0 );

	m_bind = new bind_t;
	CL_LoadBind( ev->GetString( 1 ), m_bind );
	m_vertScroll->m_pageHeight = ( (int)getSize().height - m_bind->commandheight ) / m_bind->commandheight;
	m_vertScroll->m_numItems = m_bind->binds.NumObjects();
	m_vertScroll->InitFrameAlignRight( this );
	color.set( 0, 0, 0, 0 );
	m_vertScroll->setSolidBorderColor( color );
	color.set( 0, 0, 0, 1 );
	m_vertScroll->setThumbColor( color );
	color.set( 0, 0, 0, 0 );
	m_vertScroll->setBackgroundColor( color, true );
	color.set( 0, 0, 0, 1 );
	m_vertScroll->setForegroundColor( color );
	CreateBindWidgets();
}

void UIFakkBindListLabel::Pressed( Event *ev ) {
	if ( m_bindList ) {
		if ( m_bindButton ) {
			if ( m_bindList->SetActiveRow( this ) ) {
				m_bindButton->Pressed();
				uii.StartLocalSound( m_bindButton->getPressSound().c_str() );
			}
		}

		m_bindList->Highlight( this );
	}
}

void UIFakkBindListLabel::MouseEntered( Event *ev ) {
	UILabel::MouseEntered( ev );
	if ( m_bindList ) {
		uWinMan.ActivateControl( m_bindList );
	}
}
