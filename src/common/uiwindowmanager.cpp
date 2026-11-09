#include "uiwindowmanager.h"
#include "cl_ui.h"
#include "ui_init.h"
#include "keycodes.h"
#include "uiwidget3d.h"
#include "uibutton.h"
#include "menu.h"
#include "menumanager.h"

Event W_MouseExited( "mouse_exited", EV_DEFAULT, "ffi", "xpos ypos buttons", "Mouse exiting a widget event" );

template class SafePtr<UIWidget>;

UIWindowManager::UIWindowManager() : m_lastMousePos( 0, 0 ),
									 m_dead( false ) {
	m_lastButtons = 0;
	m_mouseOverWidget = NULL;
	m_firstResponder = this;
	m_backgroundWidget = NULL;
	m_cursor = NULL;
	m_showcursor = true;
	m_font = NULL;
	m_bindactive = NULL;
	setBorderStyle( BORDER_NONE );
	m_noRescale = true;
}

Event W_MouseEntered( "mouse_entered", EV_DEFAULT, "ffi", "xpos ypos buttons", "Mouse entered a widget event" );
Event W_LeftMouseDragged( "left_mousedragged", EV_DEFAULT, "ffi", "xpos ypos buttons", "Mouse was moved in a widget with the left button down" );
Event W_RightMouseDragged( "right_mousedragged", EV_DEFAULT, "ffi", "xpos ypos buttons", "Mouse was moved in a widget with the right button down" );
Event W_CenterMouseDragged( "center_mousedragged", EV_DEFAULT, "ffi", "xpos ypos buttons", "Mouse was moved in a widget with the center button down" );
Event W_MouseMoved( "mouse_moved", EV_DEFAULT, "ffi", "xpos ypos buttons", "Mouse was moved in a widget with no buttons down" );
Event W_LeftMouseDown( "left_mouse_down", EV_DEFAULT, "ffi", "xpos ypos buttons", "Left mouse button has been pressed down" );
Event W_LeftMouseUp( "left_mouse_up", EV_DEFAULT, "ffi", "xpos ypos buttons", "Left mouse button has been released" );
Event W_RightMouseDown( "right_mouse_down", EV_DEFAULT, "ffi", "xpos ypos buttons", "Right mouse button has been pressed down" );
Event W_RightMouseUp( "right_mouse_up", EV_DEFAULT, "ffi", "xpos ypos buttons", "Right mouse button has been released" );
Event W_CenterMouseDown( "center_mouse_down", EV_DEFAULT, "ffi", "xpos ypos buttons", "Center mouse button has been pressed down" );
Event W_CenterMouseUp( "center_mouse_up", EV_DEFAULT, "ffi", "xpos ypos buttons", "Center mouse button has been released" );
Event W_AnyMouseDown( "any_mouse_down", EV_DEFAULT, "ffi", "xpos ypos buttons", "Any mouse button has been pressed" );
Event W_AnyMouseUp( "any_mouse_up", EV_DEFAULT, "ffi", "xpos ypos buttons", "Any mouse button has been released" );

UIWindowManager uWinMan;

CLASS_DECLARATION( UIWidget, UIWindowManager, NULL ) {
	{ NULL, NULL }
};
void UIWindowManager::Init( const UIRect2D &rect, const char *font ) {
	setFrame( rect );
	m_font = new UIFont( font );
}

void UIWindowManager::setBackgroundWidget( UIWidget *widget ) {
	m_backgroundWidget = widget;
	if ( widget ) {
		widget->setParent( this );
		m_backgroundWidget->setFrame( m_frame );
	}
}

void UIWindowManager::CharEvent( int ch ) {
	if ( m_activeControl ) {
		m_activeControl->CharEvent( ch );
	}
}

UIWidget *UIWindowManager::ActiveControl( void ) {
	return m_activeControl;
}

void UIWindowManager::ActivateControl( UIWidget *control ) {
	UIWidget *old;

	while ( control && ( control != this ) ) {
		if ( control->CanActivate() && control->isEnabled() ) {
			break;
		}
		control = control->getParent();
	}

	if ( control && ( control != this ) && control->CanActivate() && control->isEnabled() && ( control != m_activeControl ) ) {
		old = m_activeControl;
		if ( old ) {
			m_activeControl = NULL;
			old->SendSignal( W_Deactivated );
			old->setMouseOver( false );
			if ( m_activeControl ) {
				return;
			}
		}

		m_activeControl = control;
		control->setMouseOver( true );
		control->ActivateOrder();
		control->BringToFrontPropogated();
		control->SendSignal( W_Activated );
	}
}

void UIWindowManager::DeactivateCurrentControl( void ) {
	UIWidget *control;

	control = m_activeControl;
	if ( control ) {
		m_activeControl = NULL;
		control->SendSignal( W_Deactivated );
	}
}

UIWidget *UIWindowManager::FindNextControl( UIWidget *control ) {
	UIWidget *wid;
	bool      searching;

	if ( !control ) {
		control = this;
	}

	while ( control ) {
		wid = control->getFirstChild();
		if ( wid ) {
			if ( wid->isEnabled() && wid->CanActivate() ) {
				return wid;
			}
			control = wid;
			continue;
		}

		wid = control->getNextSibling();
		if ( wid ) {
			if ( wid->isEnabled() && wid->CanActivate() ) {
				return wid;
			}
			control = wid;
			continue;
		}

		searching = true;
		while ( control->getParent() && searching ) {
			control = control->getParent();
			if ( control->getNextSibling() ) {
				control = control->getNextSibling();
				if ( control->isEnabled() && control->isEnabled() ) {
					return control;
				}
				searching = false;
			}
		}

		if ( control == this ) {
			return NULL;
		}
	}

	return NULL;
}

UIWidget *UIWindowManager::FindPrevControl( UIWidget *control ) {
	UIWidget *wid;
	UIWidget *prev;

	wid = this;
	if ( !control ) {
		do {
			prev = wid;
			wid = FindNextControl( wid );
		} while ( wid );

		if ( prev != this ) {
			return prev;
		}
	} else {
		do {
			prev = wid;
			wid = FindNextControl( wid );
			if ( !wid ) {
				return NULL;
			}
		} while ( wid != control );

		if ( prev != this ) {
			return prev;
		}
	}

	return NULL;
}

void UIWindowManager::showCursor( bool show ) {
	m_showcursor = show;
}


void UIWindowManager::ViewEvent( UIWidget *widget, Event &ev, float *pos, int buttons ) {
	Event *event;

	if ( !widget ) {
		widget = m_firstResponder;
	}

	if ( widget && widget->isEnabled() ) {
		event = new Event( ev );
		event->AddFloat( pos[0] );
		event->AddFloat( pos[1] );
		event->AddInteger( buttons );
		widget->ProcessEvent( event );
	}
}

void UIWindowManager::setCursor( const char *name ) {
	m_cursor = RegisterShader( name );

	if ( !m_cursor ) {
		uii.Printf( "Could not register shader '%s'\n", name );
	} else {
		m_cursorname = name;
	}
}

UIWindowManager::~UIWindowManager() {
	m_dead = true;
}

UIReggedMaterial *UIWindowManager::RegisterShader( const str &name ) {
	int               i;
	UIReggedMaterial *material;
	str               shader( name );

	for ( i = 1; i <= m_materials.NumObjects(); i++ ) {
		material = m_materials.ObjectAt( i );
		if ( !strcmp( material->name.c_str(), shader.c_str() ) ) {
			return material;
		}
	}

	material = new UIReggedMaterial;
	material->name = shader;
	material->hMat = uii.RegisterShaderNoMip( shader.c_str() );
	m_materials.AddObject( material );
	return material;
}

UIReggedMaterial *UIWindowManager::RefreshShader( const str &name ) {
	int               i;
	UIReggedMaterial *material;

	for ( i = 1; i <= m_materials.NumObjects(); i++ ) {
		material = m_materials.ObjectAt( i );
		if ( !strcmp( material->name.c_str(), name.c_str() ) ) {
			material->hMat = uii.RefreshShaderNoMip( name.c_str() );
			return material;
		}
	}

	material = new UIReggedMaterial;
	material->name = name;
	material->hMat = uii.RegisterShaderNoMip( name.c_str() );
	m_materials.AddObject( material );
	return material;
}

UIReggedMaterial *UIWindowManager::RefreshStaticShader( const str &name, const str &image ) {
	int               i;
	UIReggedMaterial *material;

	for ( i = 1; i <= m_materials.NumObjects(); i++ ) {
		material = m_materials.ObjectAt( i );
		if ( !strcmp( material->name.c_str(), name.c_str() ) ) {
			material->hMat = uii.RefreshStaticShaderNoMip( name.c_str(), image.c_str() );
			return material;
		}
	}

	material = new UIReggedMaterial;
	material->name = name;
	material->hMat = uii.RegisterShaderNoMip( name.c_str() );
	m_materials.AddObject( material );
	return material;
}

int UIWindowManager::AddBinding( str name ) {
	int      i;
	Binding *element;

	for ( i = 1; i <= m_bindings.NumObjects(); i++ ) {
		if ( m_bindings.ObjectAt( i )->m_command == name ) {
			return i;
		}
	}

	element = new Binding;
	element->m_command = name;
	uii.GetKeysForCommand( name.c_str(), &element->m_key1, &element->m_key2 );
	m_bindings.AddObject( element );
	return m_bindings.IndexOfObject( element );
}

void UIWindowManager::Shutdown( void ) {
	int               i;
	UIReggedMaterial *material;
	Binding          *element;

	for ( i = m_materials.NumObjects(); i > 0; i-- ) {
		material = m_materials.ObjectAt( i );
		m_materials.RemoveObjectAt( i );
		if ( material ) {
			delete material;
		}
	}

	for ( i = m_bindings.NumObjects(); i > 0; i-- ) {
		element = m_bindings.ObjectAt( i );
		m_bindings.RemoveObjectAt( i );
		if ( element ) {
			delete element;
		}
	}

	UIWidget::Shutdown();
}

void UIWindowManager::DeactivateCurrentSmart( void ) {
	UIWidget *widget;
	UIWidget *sibling;
	UIWidget *found;
	Menu     *menu;
	UIWidget *container;

	widget = m_activeControl;
	found = NULL;
	if ( widget ) {
		while ( widget && !found ) {
			if ( widget->getParent() && ( !widget->getParent() || !widget->getParent()->m_dying ) ) {
				sibling = widget->getPrevSibling();
				while ( sibling && !found ) {
					if ( sibling->CanActivate() ) {
						found = sibling;
					}

					sibling = sibling->getPrevSibling();
				}

				if ( !found ) {
					for ( sibling = widget->getLastSibling(); sibling && sibling != widget && !found; sibling = sibling->getPrevSibling() ) {
						if ( sibling->CanActivate() ) {
							found = sibling;
						}
					}
				}

				if ( found ) {
					break;
				}
			}

			widget = widget->getParent();
		}

		if ( !found ) {
			uWinMan.DeactivateCurrentControl();
		} else {
			if ( found == &uWinMan ) {
				menu = menuManager.CurrentMenu();
				if ( menu ) {
					container = menu->GetContainerWidget();
					if ( container ) {
						found = container;
					}
				}
			}

			uWinMan.ActivateControl( found );
		}
	}
}

void UIWindowManager::ActivateFirstInContainer( void ) {
	UIWidget *widget;
	UIWidget *child;
	int       count;

	widget = m_activeControl;
	if ( widget && ( widget != this ) ) {
		do {
			if ( widget->getParent() == this ) {
				break;
			}

			widget = widget->getParent();
		} while ( widget );

		if ( widget && checkInheritance( &UIWidgetContainer::ClassInfo, widget->classinfo() ) ) {
			count = 0;
			child = ( (UIWidgetContainer *)widget )->SetActiveWidgetOrderNum( 1 );
			while ( child ) {
				if ( child->m_visible ) {
					if ( child->isEnabled() ) {
						ActivateControl( child );
						break;
					}
				}

				if ( count >= 100 ) {
					ActivateControl( child );
					break;
				}

				child = ( (UIWidgetContainer *)widget )->GetNextWidgetInOrder();
				count++;
			}
		}
	}
}

int UIWindowManager::KeyEvent( int key, int time ) {
	UIWidget *parent;
	UIWidget *widget;
	UIWidget *container;
	Menu     *menu;
	int       count;

	parent = NULL;
	if ( ( key == K_TAB ) && uii.IsKeyDown( K_CTRL ) ) {
		widget = m_activeControl;
		if ( widget && ( widget != this ) ) {
			parent = widget;
			do {
				if ( parent->getParent() == this ) {
					break;
				}

				parent = parent->getParent();
			} while ( parent );
		}

		if ( !parent ) {
			widget = getFirstChild();
		} else {
			widget = getNextChild( parent );
		}

		for ( ; widget; widget = getNextChild( widget ) ) {
			if ( !widget->isAlwaysOnBottom() && widget->CanActivate() ) {
				goto activate;
			}
		}

		for ( widget = getFirstChild(); ( widget != parent ) && widget; widget = getNextChild( widget ) ) {
			if ( !widget->isAlwaysOnBottom() && widget->CanActivate() ) {
				goto activate;
			}
		}

		return true;

activate:
		ActivateControl( widget );
		return true;
	}

	if ( m_bindactive ) {
		m_bindactive->KeyEvent( key, time );
		return true;
	}

	if ( m_activeControl ) {
		if ( !menuManager.isLocked() || ( key == K_DOWNARROW ) || ( key == K_UPARROW ) || ( key == K_LEFTARROW ) || ( key == K_RIGHTARROW ) ) {
			if ( m_activeControl->KeyEvent( key, time ) ) {
				return true;
			}
		} else {
			Com_Printf( "Menu currently locked. Ignoring button (but not directional) events. \n" );
		}
	}

	if ( ( key == K_DOWNARROW ) || ( key == K_UPARROW ) || ( key == K_LEFTARROW ) || ( key == K_RIGHTARROW ) ) {
		container = m_activeControl;
		if ( container && ( container != this ) ) {
			do {
				if ( container->getParent() == this ) {
					break;
				}

				container = container->getParent();
			} while ( container );

			if ( container && checkInheritance( &UIWidgetContainer::ClassInfo, container->classinfo() ) ) {
				count = 0;
				if ( ( key == K_DOWNARROW ) || ( key == K_RIGHTARROW ) ) {
					do {
						widget = ( (UIWidgetContainer *)container )->GetNextWidgetInOrder();
						count++;
						if ( !widget ) {
							break;
						}

						if ( widget->m_visible && widget->isEnabled() ) {
							break;
						}
					} while ( count < 100 );
				} else if ( ( key == K_UPARROW ) || ( key == K_LEFTARROW ) ) {
					do {
						widget = ( (UIWidgetContainer *)container )->GetPrevWidgetInOrder();
						count++;
						if ( !widget ) {
							break;
						}

						if ( widget->m_visible && widget->isEnabled() ) {
							break;
						}
					} while ( count < 100 );
				} else {
					widget = NULL;
				}

				if ( widget && ( widget != m_activeControl ) ) {
					ActivateControl( widget );
					if ( checkInheritance( &UIButtonBase::ClassInfo, widget->classinfo() ) && ( (UIButtonBase *)widget )->m_hoverSound.length() ) {
						uii.StartLocalSound( ( (UIButtonBase *)widget )->m_hoverSound.c_str() );
					}
				}
			}
		}
	}

	if ( key == K_JOY16 ) {
		menu = menuManager.CurrentMenu();
		if ( menu && ( menu->m_name == "controls" ) && ( active_group != "group_main" ) ) {
			str command( "ui_setcvars " );

			command += active_group;
			command += "; widgetcommand TitleBar activategroup group_main \n";
			uii.Cbuf_AddText( command.c_str() );
		}
	}

	return true;
}

UIWidget *UIWindowManager::getResponder( const UIPoint2D &pos ) {
	UIWidget *responder;
	UIWidget *widget;
	int       i;

	if ( !m_firstResponder ) {
		m_firstResponder = this;
	}

	responder = m_firstResponder;
	if ( responder != this ) {
		return responder;
	}

	for ( i = m_children.NumObjects(); i > 0; i-- ) {
		widget = m_children.ObjectAt( i );
		if ( widget != m_backgroundWidget ) {
			responder = widget->FindResponder( pos );
			if ( responder ) {
				return responder;
			}
		}
	}

	if ( m_backgroundWidget ) {
		return m_backgroundWidget->FindResponder( pos );
	}

	return this;
}

void UIWindowManager::setFirstResponder( UIWidget *responder ) {
	if ( !responder ) {
		m_firstResponder = this;
	} else {
		m_firstResponder = responder;
	}
}

UIWidget *UIWindowManager::getFirstResponder( void ) {
	UIWidget *responder;

	responder = m_firstResponder;
	if ( responder == this ) {
		return NULL;
	}

	return responder;
}

void UIWindowManager::CreateMenus( void ) {
	int       i;
	int       num;
	UIWidget *widget;
	Menu     *menu;

	menuManager.DeleteAllMenus();
	num = uWinMan.m_children.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		if ( uWinMan.m_children.ObjectAt( i )->isSubclassOf( UIWidgetContainer ) ) {
			widget = uWinMan.m_children.ObjectAt( i );
			menu = new Menu( widget->getName() );
			menu->setFullscreen( ( (UIWidgetContainer *)widget )->getFullscreen() );
			menu->setVidMode( ( (UIWidgetContainer *)widget )->getVidMode() );
			menu->setController( ( (UIWidgetContainer *)widget )->getController() );
			menu->AddMenuItem( widget );
			menu->ForceHide();
		}
	}
}

void UIWindowManager::RegisterShadersFromList( void ) {
	int               i;
	int               num;
	UIReggedMaterial *material;

	num = m_materials.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		material = m_materials.ObjectAt( i );
		material->hMat = uii.RegisterShaderNoMip( material->name.c_str() );
	}
}

str UIWindowManager::GetKeyStringForCommand( str command, int index, int shift, int *first, int *second ) {
	Binding *element;
	str      keyname;
	str      bindname;

	if ( index > m_bindings.NumObjects() ) {
		return "Invalid Command";
	}

	element = m_bindings.ObjectAt( index );
	if ( element->m_command != command ) {
		return "Invalid Command";
	}

	if ( element->m_key1 < 0 || element->m_key2 < 0 ) {
		uii.GetKeysForCommand( command.c_str(), &element->m_key1, &element->m_key2 );
	}

	if ( element->m_key2 >= 0 ) {
		bindname = uii.Key_GetBinding( element->m_key2 );
		if ( bindname != element->m_command ) {
			element->m_key2 = -1;
		}
	}

	if ( element->m_key1 >= 0 ) {
		bindname = uii.Key_GetBinding( element->m_key1 );
		if ( bindname != element->m_command ) {
			if ( element->m_key2 >= 0 ) {
				element->m_key1 = element->m_key2;
				element->m_key2 = -1;
			} else {
				element->m_key1 = -1;
			}
		}
	}

	if ( !shift ) {
		if ( element->m_key1 >= 0 ) {
			keyname = uii.KeynumToString( element->m_key1 );
		} else {
			keyname = "None";
		}
	} else {
		if ( element->m_key2 >= 0 ) {
			keyname = uii.KeynumToString( element->m_key2 );
		} else {
			keyname = "None";
		}
	}

	if ( first ) {
		*first = element->m_key1;
	}
	if ( second ) {
		*second = element->m_key2;
	}

	return keyname;
}

void UIWindowManager::BindKeyToCommand( str command, int key, int index, int shift ) {
	Binding *element;

	if ( index > m_bindings.NumObjects() ) {
		return;
	}

	element = m_bindings.ObjectAt( index );
	if ( element->m_command != command && command != "" ) {
		warning( "UIWindowManager::BindKeyToCommand", "Invalid bind command '%s' for widget command '%s' \n", command.c_str(), element->m_command.c_str() );
		return;
	}

	if ( command == "" ) {
		uii.Key_SetBinding( key, "" );
		return;
	}

	if ( !shift ) {
		if ( element->m_key1 == key ) {
			return;
		}
		if ( element->m_key2 == key ) {
			uii.Key_SetBinding( element->m_key1, "" );
			uii.Key_SetBinding( element->m_key2, "" );
			element->m_key1 = key;
			element->m_key2 = -1;
			uii.Key_SetBinding( key, command.c_str() );
		} else {
			uii.Key_SetBinding( element->m_key1, "" );
			element->m_key1 = key;
			uii.Key_SetBinding( key, command.c_str() );
		}
		return;
	}

	if ( element->m_key2 != key ) {
		if ( element->m_key1 == key ) {
			uii.Key_SetBinding( element->m_key2, "" );
		} else {
			uii.Key_SetBinding( element->m_key2, "" );
			element->m_key2 = key;
			uii.Key_SetBinding( key, command.c_str() );
		}
	}
}

void UIWindowManager::UpdateViews( void ) {
	int       i;
	int       num;
	UIWidget *widget;
	int       x;
	int       y;
	float     color[4];
	float     scalex;
	float     scaley;

	if ( m_backgroundWidget ) {
		m_backgroundWidget->Display( m_frame, 1.0f );
		num = m_children.NumObjects();
		for ( i = 1; i <= num; i++ ) {
			widget = m_children.ObjectAt( i );
			if ( widget != m_backgroundWidget ) {
				m_children.ObjectAt( i )->Display( m_frame, 1.0f );
			}
		}
	} else {
		Display( m_frame, 1.0f );
	}

	if ( m_cursor && m_showcursor && uii.guiMouse ) {
		color[0] = 1.0f;
		color[1] = 1.0f;
		color[2] = 1.0f;
		color[3] = 1.0f;
		setCursor( m_cursorname.c_str() );
		set2D();
		uii.SetColor( color );
		x = uii.mouseX;
		y = uii.mouseY;
		scalex = 1.0f;
		scaley = 1.0f;
		if ( UI_GetCvarInt( "ui_scalecursor", 1 ) ) {
			scalex = UI_GetWidthScale();
			scaley = UI_GetHeightScale();
		}
		DrawPicStretched( x, y, uii.GetShaderWidth( m_cursor->hMat ) * scalex, uii.GetShaderHeight( m_cursor->hMat ) * scaley, 0.0f, 0.0f, 1.0f, 1.0f, m_cursor->hMat );
		m_font->setColor( UWhite );
		if ( UI_GetCvarInt( "ui_drawcoords", 0 ) ) {
			Print( m_font, x + UI_GetWidthScale() * 10, y - UI_GetHeightScale() * 10, va( "%d:%d", (int)( ( x - UI_GetWidthOffset() ) / UI_GetWidthScale() ), (int)( y / UI_GetHeightScale() ) ), -1, 0.0f, 0.0f, 0.0f, UI_GetWidthScale(), UI_GetHeightScale() );
		}
	}
}

void UIWindowManager::ServiceEvents( void ) {
	SafePtr<UIWidget> hit;
	UIPoint2D         pos;
	UIWidget         *widget;
	int               buttons;

	buttons = uii.mouseButtons;
	pos.x = uii.mouseX;
	pos.y = uii.mouseY;
	widget = m_bindactive;
	if ( !widget ) {
		widget = getResponder( pos );
	}

	hit = widget;
	pos.x = hit->TransformPtX( pos.x );
	pos.y = hit->TransformPtY( pos.y );
	if ( (UIWidget *)hit != m_mouseOverWidget ) {
		ViewEvent( m_mouseOverWidget, W_MouseExited, (float *)&pos, buttons );
		ViewEvent( hit, W_MouseEntered, (float *)&pos, buttons );
	}

	if ( pos.x != m_lastMousePos.x || pos.y != m_lastMousePos.y ) {
		if ( ( buttons & 1 ) && ( m_lastButtons & 1 ) ) {
			ViewEvent( hit, W_LeftMouseDragged, (float *)&pos, buttons );
		}

		if ( ( buttons & 2 ) && ( m_lastButtons & 2 ) ) {
			ViewEvent( hit, W_RightMouseDragged, (float *)&pos, buttons );
		}

		if ( ( buttons & 4 ) && ( m_lastButtons & 4 ) ) {
			ViewEvent( hit, W_CenterMouseDragged, (float *)&pos, buttons );
		}

		if ( buttons == 0 ) {
			ViewEvent( hit, W_MouseMoved, (float *)&pos, 0 );
		}
	}

	if ( ( buttons & 1 ) != ( m_lastButtons & 1 ) ) {
		if ( buttons & 1 ) {
			uii.WantsKeyboard();
			ActivateControl( hit );
			ViewEvent( hit, W_LeftMouseDown, (float *)&pos, buttons );
		} else {
			ViewEvent( hit, W_LeftMouseUp, (float *)&pos, buttons );
		}
	}

	if ( ( buttons & 2 ) != ( m_lastButtons & 2 ) ) {
		if ( buttons & 2 ) {
			ViewEvent( hit, W_RightMouseDown, (float *)&pos, buttons );
		} else {
			ViewEvent( hit, W_RightMouseUp, (float *)&pos, buttons );
		}
	}

	if ( ( buttons & 4 ) != ( m_lastButtons & 4 ) ) {
		if ( buttons & 4 ) {
			ViewEvent( hit, W_CenterMouseDown, (float *)&pos, buttons );
		} else {
			ViewEvent( hit, W_CenterMouseUp, (float *)&pos, buttons );
		}
	}

	if ( buttons != m_lastButtons ) {
		ViewEvent( hit, W_AnyMouseDown, (float *)&pos, buttons );
		ViewEvent( hit, W_AnyMouseUp, (float *)&pos, buttons );
	}

	m_lastButtons = buttons;
	m_lastMousePos = pos;
	m_mouseOverWidget = hit;
	if ( !m_cursor ) {
		uWinMan.setCursor( "gfx/2d/mouse_arrow" );
	}
}
