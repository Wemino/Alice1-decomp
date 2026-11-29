#include "uislider.h"
#include "keycodes.h"
#include "ui_init.h"
#include "uiwindowmanager.h"
#include "uiwidget3d.h"

Event EV_AutoIncrement( "autoinc", EV_DEFAULT, NULL, NULL, "Used to auto increment the slider" );
Event EV_AutoDecrement( "autodec", EV_DEFAULT, NULL, NULL, "Used to auto decrement the slider" );
Event EV_Layout_Range( "setrange", EV_DEFAULT, "ff", "min max", "Used to set the range of a slider" );
Event EV_Layout_SliderType( "slidertype", EV_DEFAULT, "s", "sliderType(float|integer)", "Set the slider type to be floating point or integral" );
Event EV_Layout_SliderStep( "stepsize", EV_DEFAULT, "f", "stepsize", "Set the step size of the slider" );

Event EV_Layout_SliderThumbShader( "thumbshader", EV_DEFAULT, "sS", "shader depressed_shader", "Set the shader of the slider's thumb" );

Event EV_Layout_SliderLeftShader( "leftshader", EV_DEFAULT, "sS", "shader depressed_shader", "Set the shader of the slider's left arrow" );

Event EV_Layout_SliderRightShader( "rightshader", EV_DEFAULT, "sS", "shader depressed_shader", "Set the shader of the slider's right arrow" );

void UISlider::LayoutSliderThumbShader( Event *ev ) {
	m_thumbMaterial = uWinMan.RegisterShader( ev->GetString( 1 ) );
	if ( ev->NumArgs() > 1 ) {
		m_thumbPressedMaterial = uWinMan.RegisterShader( ev->GetString( 2 ) );
	} else {
		m_thumbPressedMaterial = m_thumbMaterial;
	}

	m_thumbWidth = uii.GetShaderWidth( m_thumbMaterial->hMat );
	m_initialized = false;
}

void UISlider::LayoutSliderLeftShader( Event *ev ) {
	m_prevMaterial = uWinMan.RegisterShader( ev->GetString( 1 ) );
	if ( ev->NumArgs() > 1 ) {
		m_prevPressedMaterial = uWinMan.RegisterShader( ev->GetString( 2 ) );
	} else {
		m_prevPressedMaterial = m_prevMaterial;
	}

	m_arrowWidth = uii.GetShaderWidth( m_prevMaterial->hMat );
	m_initialized = false;
}

void UISlider::LayoutSliderRightShader( Event *ev ) {
	m_nextMaterial = uWinMan.RegisterShader( ev->GetString( 1 ) );
	if ( ev->NumArgs() > 1 ) {
		m_nextPressedMaterial = uWinMan.RegisterShader( ev->GetString( 2 ) );
	} else {
		m_nextPressedMaterial = m_nextMaterial;
	}

	m_arrowWidth = uii.GetShaderWidth( m_nextMaterial->hMat );
	m_initialized = false;
}

void UISlider::LayoutSetRange( Event *ev ) {
	setRange( ev->GetFloat( 1 ), ev->GetFloat( 2 ) );
}

void UISlider::LayoutSetStep( Event *ev ) {
	setStep( ev->GetFloat( 1 ) );
}

void UISlider::LayoutSetType( Event *ev ) {
	str type( ev->GetString( 1 ) );

	if ( !Q_stricmp( type.c_str(), "float" ) ) {
		setType( SLIDER_FLOAT );
	} else if ( !Q_stricmp( type.c_str(), "integer" ) ) {
		setType( SLIDER_INTEGER );
	}
}

void UISlider::AutoIncrement( Event *ev ) {
	if ( m_nextPressed ) {
		if ( !isEnabled() || !m_nextRegion.contains( TransformPtX( uii.mouseX ), TransformPtY( uii.mouseY ) ) ) {
			Released( NULL );
		} else {
			Increment();
			PostEvent( EV_AutoIncrement, 0.1f );
		}
	}
}

void UISlider::AutoDecrement( Event *ev ) {
	if ( m_prevPressed ) {
		if ( !isEnabled() || !m_prevRegion.contains( TransformPtX( uii.mouseX ), TransformPtY( uii.mouseY ) ) ) {
			Released( NULL );
		} else {
			Decrement();
			PostEvent( EV_AutoDecrement, 0.1f );
		}
	}
}

void UISlider::Pressed( Event *ev ) {
	float x;
	float y;
	float lo;

	x = ev->GetFloat( 1 );
	y = ev->GetFloat( 2 );
	if ( m_prevRegion.contains( x, y ) ) {
		Decrement();
		m_prevPressed = true;
		CancelEventsOfType( EV_AutoDecrement );
		PostEvent( EV_AutoDecrement, 0.2f );
		return;
	}

	if ( m_nextRegion.contains( x, y ) ) {
		Increment();
		m_nextPressed = true;
		CancelEventsOfType( EV_AutoIncrement );
		PostEvent( EV_AutoIncrement, 0.2f );
		return;
	}

	m_thumbDragging = true;
	m_oldValue = m_value;
	lo = m_trackLeft;
	if ( x <= lo ) {
		m_value = m_minValue;
	} else if ( x >= m_trackRight ) {
		m_value = m_maxValue;
	} else {
		m_value = ( x - lo ) / ( m_trackRight - m_trackLeft ) * ( m_maxValue - m_minValue ) + m_minValue;
	}
	UpdateData();
}

void UISlider::UpdateData( void ) {
	if ( m_cvarName.length() ) {
		if ( m_sliderType == SLIDER_INTEGER ) {
			UI_SetCvarInt( m_cvarName.c_str(), (int)m_value );
		} else {
			UI_SetCvarFloat( m_cvarName.c_str(), m_value );
		}
	}

	if ( m_command.length() ) {
		str value;

		if ( m_sliderType == SLIDER_INTEGER ) {
			value = str( (int)m_value );
		} else {
			value = str( m_value );
		}

		uii.Cbuf_AddText( ( m_command + ' ' + value + '\n' ).c_str() );
	}
}

void UISlider::Draw( void ) {
	float     rgba[4];
	UIWidget *text;
	float     fraction;
	float     pos;

	rgba[0] = 1.0f;
	rgba[1] = 1.0f;
	rgba[2] = 1.0f;
	rgba[3] = 1.0f;

	text = m_parent->FindWidget( m_highlightTextWidget );
	if ( text ) {
		if ( m_mouseOver ) {
			text->setForegroundColor( UColor( 0.1f, 0.5f, 0.5f, 1.0f ) );
		} else {
			text->setForegroundColor( UColor( 0.199f, 0.043f, 0.043f, 1.0f ) );
		}
	}

	if ( !m_initialized ) {
		m_initialized = true;
		FrameInitialized();
	}

	UpdateUIElement();
	fraction = ( m_value - m_minValue ) / ( m_maxValue - m_minValue );
	if ( fraction > 1.0f ) {
		fraction = 1.0f;
	} else if ( fraction < 0.0f ) {
		fraction = 0.0f;
	}

	pos = (float)m_arrowWidth + m_thumbWidth * 0.5 + ( m_trackRight - m_trackLeft ) * fraction;
	uii.SetColor( rgba );
	DrawPicStretched( m_arrowWidth, 0, m_frame.size.width - 2 * m_arrowWidth, m_frame.size.height, 0, 0, 1, 1, m_barMaterial->hMat );
	if ( m_thumbMaterial ) {
		if ( m_thumbDragging ) {
			DrawPicStretched( pos - m_thumbWidth * 0.5, 0, m_thumbWidth, m_frame.size.height, 0, 0, 1, 1, m_thumbPressedMaterial->hMat );
		} else {
			DrawPicStretched( pos - m_thumbWidth * 0.5, 0, m_thumbWidth, m_frame.size.height, 0, 0, 1, 1, m_thumbMaterial->hMat );
		}
	} else {
		Draw3DBox( pos - m_thumbWidth * 0.5, 0, m_thumbWidth, m_frame.size.height, false, m_border_color, m_screenAlpha );
	}

	if ( highlight_material && m_mouseOver ) {
		DrawPicStretched( pos - m_thumbWidth * 0.5, 0, m_thumbWidth, m_frame.size.height, 0, 0, 1, 1, highlight_material->hMat );
	}

	uii.SetColor( rgba );
	if ( m_prevMaterial == m_prevPressedMaterial ) {
		Draw3DBox( 0, 0, m_arrowWidth, m_frame.size.height, m_prevPressed, m_border_color, m_screenAlpha );
		DrawPicStretched( 0, 0, m_arrowWidth, m_frame.size.height, 0, 0, 1, 1, m_prevMaterial->hMat );
	} else if ( m_prevPressed ) {
		DrawPicStretched( 0, 0, m_arrowWidth, m_frame.size.height, 0, 0, 1, 1, m_prevPressedMaterial->hMat );
	} else {
		DrawPicStretched( 0, 0, m_arrowWidth, m_frame.size.height, 0, 0, 1, 1, m_prevMaterial->hMat );
	}

	if ( m_nextMaterial == m_nextPressedMaterial ) {
		Draw3DBox( m_frame.size.width - m_arrowWidth, 0, m_arrowWidth, m_frame.size.height, m_nextPressed, m_border_color, m_screenAlpha );
		DrawPicStretched( ( m_frame.size.width - m_arrowWidth ) + 2.0, 2.0, m_arrowWidth - 4, m_frame.size.height - 4.0, 0, 0, 1, 1,
			m_nextMaterial->hMat );
	} else if ( m_nextPressed ) {
		DrawPicStretched( m_frame.size.width - m_arrowWidth, 0, m_arrowWidth, m_frame.size.height, 0, 0, 1, 1, m_nextPressedMaterial->hMat );
	} else {
		DrawPicStretched( m_frame.size.width - m_arrowWidth, 0, m_arrowWidth, m_frame.size.height, 0, 0, 1, 1, m_nextMaterial->hMat );
	}
}

CLASS_DECLARATION( UIWidget, UISlider, NULL ) {
	{ &W_LeftMouseDown, &UISlider::Pressed },
	{ &W_LeftMouseDragged, &UISlider::MouseDragged },
	{ &W_LeftMouseUp, &UISlider::Released },
	{ &W_MouseExited, &UISlider::MouseExited },
	{ &W_MouseEntered, &UISlider::MouseEntered },
	{ &EV_AutoIncrement, &UISlider::AutoIncrement },
	{ &EV_AutoDecrement, &UISlider::AutoDecrement },
	{ &EV_Layout_Range, &UISlider::LayoutSetRange },
	{ &EV_Layout_SliderType, &UISlider::LayoutSetType },
	{ &EV_Layout_SliderStep, &UISlider::LayoutSetStep },
	{ &EV_Layout_SliderThumbShader, &UISlider::LayoutSliderThumbShader },
	{ &EV_Layout_SliderLeftShader, &UISlider::LayoutSliderLeftShader },
	{ &EV_Layout_SliderRightShader, &UISlider::LayoutSliderRightShader },
	{ NULL, NULL }
};
void UISlider::setType( int type ) {
	m_sliderType = type;
}

void UISlider::setRange( float min, float max ) {
	m_minValue = min;
	m_maxValue = max;
}

void UISlider::FrameInitialized( void ) {
	float width;

	m_prevRegion.pos.x = m_clippedFrame.pos.x;
	m_prevRegion.pos.y = m_clippedFrame.pos.y;
	width = m_arrowWidth;
	m_prevRegion.size.width = width;
	m_prevRegion.size.height = m_frame.size.height;
	m_nextRegion.pos.x = ( m_clippedFrame.size.width - width ) + m_clippedFrame.pos.x;
	m_nextRegion.pos.y = m_clippedFrame.pos.y;
	m_nextRegion.size.width = width;
	m_nextRegion.size.height = m_frame.size.height;
	m_sliderRegion.pos.x = width + m_clippedFrame.pos.x;
	m_sliderRegion.pos.y = m_clippedFrame.pos.y;
	m_sliderRegion.size.width = m_thumbWidth - width;
	m_sliderRegion.size.height = m_frame.size.height;
	m_trackLeft = (int)( ( width + m_clippedFrame.pos.x ) + m_thumbWidth * 0.5 );
	m_trackRight = (int)( ( m_frame.size.width + m_clippedFrame.pos.x ) - ( width + m_thumbWidth * 0.5 ) );
}

void UISlider::Increment( void ) {
	float value;

	value = m_stepSize + m_value;
	m_value = value;

	if ( m_stepSize > 0 ) {
		if ( m_minValue > value )
			m_value = m_minValue;
		if ( m_value > m_maxValue )
			m_value = m_maxValue;
	} else {
		if ( m_minValue < value )
			m_value = m_minValue;
		if ( m_value < m_maxValue )
			m_value = m_maxValue;
	}

	UpdateData();
}

void UISlider::Decrement( void ) {
	float value;

	value = m_value - m_stepSize;
	m_value = value;

	if ( m_stepSize > 0 ) {
		if ( m_minValue > value )
			m_value = m_minValue;
		if ( m_value > m_maxValue )
			m_value = m_maxValue;
	} else {
		if ( m_minValue < value )
			m_value = m_minValue;
		if ( m_value < m_maxValue )
			m_value = m_maxValue;
	}

	UpdateData();
}

int UISlider::KeyEvent( int key, int time ) {
	if ( key == K_RIGHTARROW ) {
		Increment();
		return 1;
	}

	if ( key == K_LEFTARROW ) {
		Decrement();
		return 1;
	}

	return 0;
}


void UISlider::MouseExited( Event *ev ) {
	if ( m_thumbDragging ) {
		m_value = m_oldValue;
		UpdateData();
	}

	m_thumbDragging = false;
	m_prevPressed = false;
	m_nextPressed = false;
	m_mouseOver = false;
}

void UISlider::UpdateUIElement( void ) {
	if ( m_cvarName.length() ) {
		m_value = UI_GetCvarFloat( m_cvarName.c_str(), 0.0f );
	}
}

void UISlider::Released( Event *ev ) {
	m_prevPressed = false;
	m_nextPressed = false;
	m_thumbDragging = false;
}

UISlider::UISlider() : m_sliderRegion( 0, 0, 0, 0 ), m_prevRegion( 0, 0, 0, 0 ), m_nextRegion( 0, 0, 0, 0 ) {
	m_minValue = 0;
	m_maxValue = 100;
	m_value = 0;
	m_oldValue = 0;
	m_thumbWidth = 12;
	m_sliderType = SLIDER_INTEGER;
	m_stepSize = 1;
	m_arrowWidth = 12;
	m_prevPressed = false;
	m_nextPressed = false;
	m_thumbDragging = false;
	m_initialized = false;
	m_thumbMaterial = NULL;
	m_thumbPressedMaterial = NULL;
	m_prevMaterial = uWinMan.RegisterShader( "ui/control/hslider_prev" );
	m_prevPressedMaterial = uWinMan.RegisterShader( "ui/control/hslider_prev_pressed" );
	m_nextMaterial = uWinMan.RegisterShader( "ui/control/hslider_next" );
	m_nextPressedMaterial = uWinMan.RegisterShader( "ui/control/hslider_next_pressed" );
	m_thumbMaterial = uWinMan.RegisterShader( "ui/control/hslider_indicator" );
	m_thumbPressedMaterial = uWinMan.RegisterShader( "ui/control/hslider_indicator" );
	m_barMaterial = uWinMan.RegisterShader( "ui/control/hslider_bar" );
	if ( !highlight_material ) {
		highlight_material = uWinMan.RegisterShader( "highlight" );
	}

	AllowActivate( true );
}

void UISlider::MouseEntered( Event *ev ) {
	int  pressed;
	bool active;

	pressed = ev->GetInteger( 3 );
	active = uWinMan.ActiveControl() == this;

	uWinMan.ActivateControl( this );
	m_mouseOver = true;

	if ( !( pressed & 1 ) ) {
		Released( NULL );
	} else if ( active ) {
		Pressed( ev );
	}
}

void UISlider::MouseDragged( Event *ev ) {
	float x;
	float y;

	x = ev->GetFloat( 1 );
	y = ev->GetFloat( 2 );
	if ( m_thumbDragging ) {
		if ( x <= m_trackLeft ) {
			m_value = m_minValue;
		} else if ( x >= m_trackRight ) {
			m_value = m_maxValue;
		} else {
			m_value = ( ( x - m_trackLeft ) / ( m_trackRight - m_trackLeft ) ) * ( m_maxValue - m_minValue ) + m_minValue;
		}

		UpdateData();
		return;
	}

	if ( ( !m_prevPressed && m_prevRegion.contains( x, y ) ) || ( !m_nextPressed && m_nextRegion.contains( x, y ) ) ) {
		Pressed( ev );
	}
}
