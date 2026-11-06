#include "uiwidget.h"
#include "cl_ui.h"
#include "uiwidget3d.h"
#include "uiwindowmanager.h"
#include "uiautoscroll.h"
UBorderColor::UBorderColor( const UColor &color )
	: m_dark( color ), m_reallyDark( color ), m_light( 0, 0, 0, 1 ), m_original( 0, 0, 0, 1 ) {
	m_dark.ScaleColor( 2.0f / 3.0f );
	m_reallyDark.ScaleColor( 1.0f / 3.0f );

	UColorHSV hsv( color );

	hsv.s *= 0.75f;
	hsv.v *= 4.0f / 3.0f;

	UColor light( hsv );

	m_light = light;
	m_original = color;
}

void UIWidget::setMotionType( int value ) {
	m_motionType = value;
}

int UIWidget::getMotionType( void ) {
	return m_motionType;
}

int UIWidget::getOrderNumber( void ) {
	return m_orderNumber;
}

void SetColor( const UColor &color, float alpha ) {
	float rgba[4];

	rgba[0] = color.r;
	rgba[1] = color.g;
	rgba[2] = color.b;
	rgba[3] = color.a * alpha;

	uii.SetColor( rgba );
}

void DrawBox( float x, float y, float width, float height, const UColor &color, float alpha, bool nonscaled ) {
	if ( !nonscaled ) {
		float vWidth = UI_GetWidthScale();
		float vHeight = UI_GetHeightScale();

		x = vWidth * x;
		y = vHeight * y;
		width = vWidth * width;
		height = vHeight * height;
	}

	SetColor( color, alpha );
	uii.DrawBox( (int)x, (int)y, (int)width, (int)height );
}

void Draw3DBox( float x, float y, float width, float height, bool indent, const UBorderColor &color, float alpha, bool nonscaled ) {
	if ( indent ) {
		::DrawBox( x, y, 1.0, height - 1.0, color.m_dark, alpha, nonscaled );
		::DrawBox( x + 1.0, y + 1.0, 1.0, height - 3.0, color.m_reallyDark, alpha, nonscaled );
		::DrawBox( x, y, width - 1.0, 1.0, color.m_dark, alpha, nonscaled );
		::DrawBox( x + 1.0, y + 1.0, width - 3.0, 1.0, color.m_reallyDark, alpha, nonscaled );
		::DrawBox( x + width - 1.0, y, 1.0, height, color.m_light, alpha, nonscaled );
		::DrawBox( x, y + height - 1.0, width, 1.0, color.m_light, alpha, nonscaled );
	} else {
		::DrawBox( x + width - 2.0, y + 1.0, 1.0, height - 2.0, color.m_dark, alpha, nonscaled );
		::DrawBox( x + width - 1.0, y, 1.0, height, color.m_reallyDark, alpha, nonscaled );
		::DrawBox( x + 1.0, y + height - 2.0, width - 2.0, 1.0, color.m_dark, alpha, nonscaled );
		::DrawBox( x, y + height - 1.0, width, 1.0, color.m_reallyDark, alpha, nonscaled );
		::DrawBox( x, y, 1.0, height - 1.0, color.m_light, alpha, nonscaled );
		::DrawBox( x, y, width - 1.0, 1.0, color.m_light, alpha, nonscaled );
	}
}

void DrawMac3DBox( const UIRect2D &rect, bool indent, const UBorderColor &color, int inset, float alpha, bool nonscaled ) {
	float x, y, w, h;

	x = rect.pos.x + inset;
	y = rect.getMinY() + inset;
	w = rect.size.width - inset * 2;
	h = rect.size.height - inset * 2;

	if ( indent ) {
		::DrawBox( x + 1.0, y + 1.0, w - 2.0, h - 2.0, color.m_dark, alpha, nonscaled );
		::DrawBox( x, y, w, 1.0, color.m_reallyDark, alpha, nonscaled );
		::DrawBox( x, y + 1.0, 1.0, h - 2.0, color.m_reallyDark, alpha, nonscaled );
		::DrawBox( x + w - 1.0, y + 1.0, 1.0, h - 1.0, color.m_light, alpha, nonscaled );
		::DrawBox( x, y + h - 1.0, w - 1.0, 1.0, color.m_light, alpha, nonscaled );
	} else {
		::DrawBox( x, y, w, 1.0, color.m_light, alpha, nonscaled );
		::DrawBox( x, y + 1.0, 1.0, h - 2.0, color.m_light, alpha, nonscaled );
		::DrawBox( x + w - 1.0, y + 1.0, 1.0, h - 1.0, color.m_dark, alpha, nonscaled );
		::DrawBox( x, y + h - 1.0, w - 1.0, 1.0, color.m_dark, alpha, nonscaled );
	}
}

void DrawBoxWithSolidBorder( const UIRect2D &rect, const UColor &inside, const UColor &outside, int size, int style, float alpha, bool nonscaled ) {
	float s;
	float twos;

	if ( style & BOXSTYLE_FILL ) {
		twos = 2 * size;
		s = size;
		::DrawBox( s + rect.pos.x, s + rect.pos.y, rect.size.width - twos, rect.size.height - twos, inside, alpha, nonscaled );
	}

	if ( size && ( style & BOXSTYLE_BORDER ) ) {
		s = size;
		::DrawBox( rect.pos.x, rect.pos.y, s, rect.size.height - s, outside, alpha, nonscaled );
		::DrawBox( s + rect.pos.x, rect.pos.y, rect.size.width - s, s, outside, alpha, nonscaled );
		::DrawBox( rect.pos.x + rect.size.width - s, s + rect.pos.y, s, rect.size.height - s, outside, alpha, nonscaled );
		::DrawBox( rect.pos.x, rect.pos.y + rect.size.height - s, rect.size.width - s, s, outside, alpha, nonscaled );
	}
}


Event W_Destroyed( "widget_destroyed", EV_DEFAULT, NULL, NULL, "Specifies that the widget has been destroyed." );
Event W_SizeChanged( "size_changed", EV_DEFAULT, NULL, NULL, "Specifies that the size of the widget has changed." );
Event W_FrameChanged( "frame_changed", EV_DEFAULT, NULL, NULL, "Specifies that the frame has changed." );
Event W_OriginChanged( "origin_changed", EV_DEFAULT, NULL, NULL, "Specifies that the origin f the widget has changed." );
Event W_Activated( "activated", EV_DEFAULT, NULL, NULL, "Signals that the widget has been activated." );
Event W_Deactivated( "deactivated", EV_DEFAULT, NULL, NULL, "Signals that the widget has been deactivated." );
Event EV_Widget_Hide( "hide", EV_DEFAULT, NULL, NULL, "Hides the widget." );
Event EV_Widget_Enable( "enable", EV_DEFAULT, NULL, NULL, "enable the widget." );
Event EV_Widget_Disable( "disable", EV_DEFAULT, NULL, NULL, "enable the widget." );
Event EV_Widget_NoRescale( "norescale", EV_DEFAULT, NULL, NULL, "widget will not scale with resolution" );
Event EV_Widget_AllowActivate( "allowactivate", EV_DEFAULT, "s", "bool", "true or false" );
Event W_RealignWidget( "realign_widget", EV_DEFAULT, NULL, NULL, "Specifies that the widget has been realigned." );
Event W_Draw( "draw_widget", EV_DEFAULT, NULL, NULL, "Draw the widget." );
Event EV_Layout_Size( "size", EV_DEFAULT, "ffff", "x y width height", "Set the size of the widget" );
Event EV_Layout_Rect( "rect", EV_DEFAULT, "ffff", "x y width height", "Set the rect of the widget" );
Event EV_Layout_Neverdraw( "neverdraw", EV_DEFAULT, NULL, NULL, "Forces the control to never draw" );
Event EV_Layout_TriggerWait( "triggerwait", EV_DEFAULT, NULL, NULL, "Starts wait countdown" );
Event EV_Layout_InverseAlpha( "inversealpha", EV_DEFAULT, NULL, NULL, "Inverts the fadin param." );
Event EV_Layout_Noinput( "noinput", EV_DEFAULT, NULL, NULL, "Forces the control to never draw" );
Event EV_Layout_ForceScissor( "forcescissor", EV_DEFAULT, NULL, NULL, "Forces the control to scissor visible region" );
Event EV_Layout_ShowCvar( "showcvar", EV_DEFAULT, "s", "cvar", "Links the visibility of widget to cvar [0 or 1]" );
Event EV_Layout_ShowIfAlive( "showifalive", EV_DEFAULT, NULL, NULL, "Shows control only if alice is alive" );
Event EV_Layout_Name( "name", EV_DEFAULT, "s", "name", "Set the name of the widget" );
Event EV_Layout_Title( "title", EV_DEFAULT, "s", "title", "Set the title of the widget to be displayed in the center of it" );
Event EV_Layout_Font( "font", EV_DEFAULT, "s", "title", "Set the font of the widget" );
Event EV_Layout_FontJustify( "fontjustify", EV_DEFAULT, "ss", "horiz vert", "Sets the justification of the font" );
Event EV_Layout_FontAngle( "fontangle", EV_DEFAULT, "f", "value", "Sets rotation angle of font.Use this for non-orthogonal labels" );
Event EV_Layout_FontScale( "fontscale", EV_DEFAULT, "f", "value", "Sets scale of widget's font." );
Event EV_Layout_FontSpacing( "fontspacing", EV_DEFAULT, "iI", "horiz vert", "Sets spacing between charactersUse this on closely spaced fonts" );
Event EV_Layout_FontPos( "fontpos", EV_DEFAULT, "ff", "x y", "Sets relative position of font" );
Event EV_Layout_BGColor( "bgcolor", EV_DEFAULT, "ffff", "red green blue alpha", "Set the background color of the widget" );
Event EV_Layout_FGColor( "fgcolor", EV_DEFAULT, "ffff", "red green blue alpha", "Set the foreground color of the widget" );
Event EV_Layout_Borderstyle( "borderstyle", EV_DEFAULT, "s", "style", "Set the borderstyle of the widget(NONE, 3D_BORDER, INDENT_BORDER) " );
Event EV_Layout_BorderColor( "bordercolor", EV_DEFAULT, "ffff", "red green blue alpha", "Set the border color of the widget" );
Event EV_Layout_Shader( "shader", EV_DEFAULT, "s", "shaderName", "Set the shader to draw on the background of the widget" );
Event EV_Layout_TileShader( "tileshader", EV_DEFAULT, "s", "shaderName", "Set the shader to draw tiled on the background of the widget" );
Event EV_Layout_HoverShader( "hovershader", EV_DEFAULT, "s", "shaderName", "Set the shader to on the background of the widget when the mouse is over the widget" );
Event EV_Layout_StaticShader( "staticshader", EV_DEFAULT, "is", "slotIndex shaderName", "Allocates a slot in the static shader arena" );
Event EV_Layout_FadeIn( "fadein", EV_DEFAULT, "f", "fadetime", "Set the amount of time it takes for the widget to fade in" );
Event EV_Layout_FadeOverlay( "fadeoverlay", EV_DEFAULT, "f", "fadetime", "Set the amount of time it takes for the widget to fade in" );
Event EV_Layout_StopSound( "stopsound", EV_DEFAULT, "s", "soundName", "Set the sound to be played when the widget stops moving" );
Event EV_Layout_ClickSound( "clicksound", EV_DEFAULT, "s", "soundName", "Set the sound to be played when the widget is clicked" );
Event EV_Layout_Stretch( "stretch", EV_DEFAULT, "s", "stretchdir", "Set the widget to be stretched horizontally or vertically across the screen" );
Event EV_Layout_InitData( "initdata", EV_DEFAULT, "s", "datastring", "Set the linkcvar to be initialized to this value" );
Event EV_Layout_Direction( "direction", EV_DEFAULT, "sFFF", "direction time deltaorgX deltaorgY", "Set the direction the widget will appear from on the screen\n(from_top, from_bottom, from_left, or from_right)\nTime is specified to determine how fast the widget will scroll in\n" );
Event EV_Layout_Align( "align", EV_DEFAULT, "s", "alignment", "Set the side of the screen to align the widget(left right top bottom)" );
Event EV_Layout_StuffCommand( "stuffcommand", EV_DEFAULT, "s", "command", "Set the command to be stuffed when the widget is clicked" );
Event EV_Layout_WaitCommand( "waitcommand", EV_DEFAULT, "si", "command msec", "Set the command to be stuffed when the required time elapses" );
Event EV_Layout_MouseEnterCmd( "mouseEnterCmd", EV_DEFAULT, "s", "command", "Set the command to be stuffed when the widget enters hover state" );
Event EV_Layout_MouseExitCmd( "mouseExitCmd", EV_DEFAULT, "s", "command", "Set the command to be stuffed when the widget exits hover state" );
Event EV_Layout_ResetMotion( "resetmotion", EV_DEFAULT, "s", "type", "Reset widget movement [type = in or out]" );
Event EV_Layout_MotionDelay( "motiondelay", EV_DEFAULT, "s", "seconds", "Delays motion by number of seconds" );
Event EV_Layout_LinkCvar( "linkcvar", EV_DEFAULT, "s", "cvarname", "Set the cvar that will be updated when the widget is changed" );
Event EV_Layout_NoParentClipping( "noparentclip", EV_DEFAULT, NULL, NULL, "Set the widget to not be clipped by the parent widget" );
Event EV_Layout_NoParentAdjustment( "noparentadjust", EV_DEFAULT, NULL, NULL, "Set the widget to not be adjusted by the parent widget" );
Event EV_Widget_HideCommand( "hidecommand", EV_DEFAULT, "s", "command", "Set a command to be executed when the widget is hidden" );
Event EV_Widget_ShowCommand( "showcommand", EV_DEFAULT, "s", "command", "Set a command to be executed when the widget is shown" );
Event EV_Widget_KeyCommand( "keycommand", EV_DEFAULT, "ss", "key command", "Set a command to be executed when proper key is pressed" );
Event EV_Widget_OrderNumber( "ordernumber", EV_DEFAULT, "d", "num", "Set the order the widget should be activated in" );
Event EV_Widget_GroupId( "groupid", EV_DEFAULT, "s", "groupname", "Set the group id for hiding/showing groups of controls" );
Event EV_Widget_ActivateGroup( "activategroup", EV_DEFAULT, "s", "groupname", "Activates group and hides all others" );
Event EV_Widget_EnableGroup( "enablegroup", EV_DEFAULT, "s", "groupname", "Enables group, does not affect other groups" );
Event EV_Widget_DisableGroup( "disablegroup", EV_DEFAULT, "s", "groupname", "Disables group, does not affect other groups" );
Event EV_Layout_AliasCache( "aliascache", EV_DEFAULT, "ssSSSSSS", "alias realPath arg1 arg2 arg3 arg4 arg5 arg6", "Create an alias to the specified path and cache the resource" );
Event EV_Widget_HighlightTextWidget( "highlighttextwidget", EV_DEFAULT, "s", "widgetname", "Sets the highlight text widget" );

CLASS_DECLARATION( USignal, UIWidget, NULL ) {
	{ &EV_Widget_Hide, &UIWidget::Hide },
	{ &EV_Layout_Size, &UIWidget::LayoutSize },
	{ &EV_Layout_Rect, &UIWidget::LayoutRect },
	{ &EV_Layout_Neverdraw, &UIWidget::LayoutNeverdraw },
	{ &EV_Layout_TriggerWait, &UIWidget::LayoutTriggerWait },
	{ &EV_Layout_InverseAlpha, &UIWidget::LayoutInverseAlpha },
	{ &EV_Layout_Noinput, &UIWidget::LayoutNoinput },
	{ &EV_Layout_ForceScissor, &UIWidget::LayoutForceScissor },
	{ &EV_Layout_ShowCvar, &UIWidget::LayoutShowCvar },
	{ &EV_Layout_ShowIfAlive, &UIWidget::LayoutShowIfAlive },
	{ &EV_Layout_Name, &UIWidget::LayoutName },
	{ &EV_Layout_Title, &UIWidget::LayoutTitle },
	{ &EV_Layout_Font, &UIWidget::LayoutFont },
	{ &EV_Layout_FontJustify, &UIWidget::LayoutFontJustify },
	{ &EV_Layout_FontAngle, &UIWidget::LayoutFontAngle },
	{ &EV_Layout_FontScale, &UIWidget::LayoutFontScale },
	{ &EV_Layout_FontSpacing, &UIWidget::LayoutFontSpacing },
	{ &EV_Layout_FontPos, &UIWidget::LayoutFontPos },
	{ &EV_Layout_BGColor, &UIWidget::LayoutBgColor },
	{ &EV_Layout_FGColor, &UIWidget::LayoutFgColor },
	{ &EV_Layout_Borderstyle, &UIWidget::LayoutBorderStyle },
	{ &EV_Layout_BorderColor, &UIWidget::LayoutBorderColor },
	{ &EV_Layout_Shader, &UIWidget::LayoutShader },
	{ &EV_Layout_TileShader, &UIWidget::LayoutTileShader },
	{ &EV_Layout_HoverShader, &UIWidget::LayoutHoverShader },
	{ &EV_Layout_StaticShader, &UIWidget::LayoutStaticShader },
	{ &EV_Layout_FadeIn, &UIWidget::LayoutFadeIn },
	{ &EV_Layout_FadeOverlay, &UIWidget::LayoutFadeOverlay },
	{ &EV_Layout_StopSound, &UIWidget::LayoutStopSound },
	{ &EV_Layout_ClickSound, &UIWidget::LayoutClickSound },
	{ &EV_Layout_Stretch, &UIWidget::LayoutStretch },
	{ &EV_Layout_InitData, &UIWidget::LayoutInitData },
	{ &EV_Layout_Direction, &UIWidget::LayoutDirection },
	{ &EV_Layout_Align, &UIWidget::LayoutAlign },
	{ &EV_Layout_NoParentClipping, &UIWidget::LayoutNoParentClipping },
	{ &EV_Layout_NoParentAdjustment, &UIWidget::LayoutNoParentAdjustment },
	{ &EV_Layout_StuffCommand, &UIWidget::LayoutStuffCommand },
	{ &EV_Layout_WaitCommand, &UIWidget::LayoutWaitCommand },
	{ &EV_Layout_MouseEnterCmd, &UIWidget::LayoutMouseEnterCmd },
	{ &EV_Layout_MouseExitCmd, &UIWidget::LayoutMouseExitCmd },
	{ &EV_Layout_ResetMotion, &UIWidget::LayoutResetMotion },
	{ &EV_Layout_MotionDelay, &UIWidget::LayoutMotionDelay },
	{ &EV_Layout_LinkCvar, &UIWidget::LayoutLinkCvar },
	{ &EV_Layout_AliasCache, &UIWidget::LayoutAliasCache },
	{ &EV_Widget_HighlightTextWidget, &UIWidget::LayoutHighlightTextWidget },
	{ &EV_Widget_ShowCommand, &UIWidget::ShowCommand },
	{ &EV_Widget_HideCommand, &UIWidget::HideCommand },
	{ &EV_Widget_KeyCommand, &UIWidget::KeyCommand },
	{ &EV_Widget_OrderNumber, &UIWidget::LayoutOrderNumber },
	{ &EV_Widget_GroupId, &UIWidget::LayoutGroupId },
	{ &EV_Widget_ActivateGroup, &UIWidget::ActivateGroup },
	{ &EV_Widget_EnableGroup, &UIWidget::EnableGroup },
	{ &EV_Widget_DisableGroup, &UIWidget::DisableGroup },
	{ &EV_Widget_Enable, &UIWidget::EnableEvent },
	{ &EV_Widget_Disable, &UIWidget::DisableEvent },
	{ &EV_Widget_NoRescale, &UIWidget::NoRescaleEvent },
	{ &EV_Widget_AllowActivate, &UIWidget::AllowActivateEvent },
	{ &W_SizeChanged, &UIWidget::OnSizeChanged },
	{ NULL, NULL }
};

str active_group;
void UIWidget::LayoutNoParentAdjustment( Event *ev ) {
	m_flags |= WF_NOPARENTADJUST;
}

void UIWidget::LayoutNoParentClipping( Event *ev ) {
	m_flags |= WF_NOPARENTCLIP;
}

void UIWidget::LayoutNeverdraw( Event *ev ) {
	m_neverDraw = true;
	m_noInput = true;
}

void UIWidget::LayoutInverseAlpha( Event *ev ) {
	m_inverseAlpha = true;
}

void UIWidget::LayoutNoinput( Event *ev ) {
	m_noInput = true;
}

void UIWidget::LayoutShowIfAlive( Event *ev ) {
	if ( uii.IsPlayerAlive() ) {
		setShow( true );
	} else {
		setShow( false );
	}
}

void UIWidget::Hide( Event *ev ) {
	setShow( false );
}

UIWidget *UIWidget::getParent( void ) {
	return m_parent;
}

bool UIWidget::isEnabled( void ) {
	return m_enabled;
}

bool UIWidget::getShow( void ) {
	return m_visible;
}

void UIWidget::setBackgroundColor( const UColor &color, bool setbordercolor ) {
	m_backgroundColor = color;
	if ( setbordercolor ) {
		UBorderColor border( color );

		m_border_color = border;
	}
}

UColor UIWidget::getForegroundColor( void ) {
	return m_foregroundColor;
}

int UIWidget::getBorderStyle( void ) {
	return m_borderstyle;
}

UIPoint2D UIWidget::getOrigin( void ) {
	return m_origin;
}

UIPoint2D UIWidget::getLocalPoint( const UIPoint2D &pos ) {
	if ( m_parent ) {
		UIPoint2D p( pos.x - m_screenFrame.pos.x, pos.y - m_screenFrame.pos.y );

		return UIPoint2D( p.x - m_origin.x, p.y - m_origin.y );
	}

	return UIPoint2D( pos.x - m_origin.x, pos.y - m_origin.y );
}

UIPoint2D UIWidget::getGlobalPoint( const UIPoint2D &pos ) {
	if ( m_parent ) {
		UIPoint2D p( m_screenFrame.pos.x + pos.x, m_screenFrame.pos.y + pos.y );

		return UIPoint2D( m_origin.x + p.x, m_origin.y + p.y );
	}

	return UIPoint2D( m_origin.x + pos.x, m_origin.y + pos.y );
}

void UIWidget::DrawBox( float x, float y, float w, float h, const UColor &color, float alpha ) {
	if ( m_forceScissor || m_nonScaled ) {
		::DrawBox( x, y, w, h, color, alpha, m_nonScaled );
	} else {
		::DrawBox( m_clippedFrame.pos.x + x, m_clippedFrame.pos.y + y, w, h, color, alpha, false );
	}
}

void UIWidget::Draw3DBox( float x, float y, float w, float h, bool t, const UBorderColor &border, float alpha ) {
	if ( m_forceScissor || m_nonScaled ) {
		::Draw3DBox( x, y, w, h, t, border, alpha, m_nonScaled );
	} else {
		::Draw3DBox( m_clippedFrame.pos.x + x, m_clippedFrame.pos.y + y, w, h, t, border, alpha, false );
	}
}

void UIWidget::DrawMac3DBox( const UIRect2D &rect, bool indent, const UBorderColor &color, int inset, float alpha ) {
	if ( m_forceScissor || m_nonScaled ) {
		::DrawMac3DBox( rect, indent, color, inset, alpha, m_nonScaled );
	} else {
		::DrawMac3DBox( UIRect2D( m_clippedFrame.pos.x + rect.pos.x, rect.pos.y + m_clippedFrame.pos.y, rect.size.width, rect.size.height ),
			indent, color, inset, alpha, false );
	}
}

void UIWidget::DrawBoxWithSolidBorder( const UIRect2D &r, const UColor &inside, const UColor &outside, int size, int style, float alpha ) {
	if ( m_forceScissor || m_nonScaled ) {
		::DrawBoxWithSolidBorder( r, inside, outside, size, style, alpha, m_nonScaled );
	} else {
		::DrawBoxWithSolidBorder( UIRect2D( m_clippedFrame.pos.x + r.pos.x, r.pos.y + m_clippedFrame.pos.y, r.size.width, r.size.height ),
			inside, outside, size, style, alpha, false );
	}
}

void UIWidget::Print( UIFont *font, float x, float y, const char *text, int maxlen, float angle, float hspacing, float vspacing, float sx, float sy ) {
	if ( m_forceScissor || m_nonScaled ) {
		font->Print( x, y, text, maxlen, angle, hspacing, vspacing, sx * m_fontScale, sy * m_fontScale );
	} else {
		font->Print( m_screenFrame.pos.x + x, m_screenFrame.pos.y + y, text, maxlen, angle, hspacing, vspacing, sx * m_fontScale, sy * m_fontScale );
	}
}

void UIWidget::PrintJustified( UIFont *font, const UIRect2D &rect, int horz, int vert, const char *text, float angle, float hspacing, float vspacing, float sx, float sy ) {
	UIWidget *self = this;

	if ( m_forceScissor || m_nonScaled ) {
		font->PrintJustified( rect, horz, vert, text, angle, hspacing, vspacing, sx * m_fontScale, sy * self->m_fontScale );
	} else {
		font->PrintJustified( UIRect2D( m_screenFrame.pos.x + rect.pos.x, rect.pos.y + m_screenFrame.pos.y, rect.size.width, rect.size.height ), horz, vert, text, angle, hspacing, vspacing, sx * m_fontScale, sy * self->m_fontScale );
	}
}

void UIWidget::set2D( void ) {
	float     vWidth = UI_GetWidthScale();
	float     vHeight = UI_GetHeightScale();
	UIRect2D  frame = m_screenFrame;
	UIRect2D  clip = m_clippedFrame;
	UIPoint2D origin = m_clippedOrigin;

	if ( !m_nonScaled ) {
		frame.pos.x = frame.pos.x * vWidth + UI_GetWidthOffset();
		frame.pos.y *= vHeight;
		frame.size.width *= vWidth;
		frame.size.height *= vHeight;
		clip.pos.x = clip.pos.x * vWidth + UI_GetWidthOffset();
		clip.pos.y *= vHeight;
		clip.size.width *= vWidth;
		clip.size.height *= vHeight;
		origin.x *= vWidth;
		origin.y *= vHeight;

		if ( !m_forceScissor ) {
			uii.SetFull2DWindow( qfalse );
			return;
		}
	}

	float right = origin.x + frame.size.width;
	float bottom = origin.y + frame.size.height;

	uii.Set2DWindow( frame.pos.x + 0.0, uii.vidHeight - (int)( frame.pos.y + frame.size.height ), frame.size.width, frame.size.height,
		origin.x, right, bottom, origin.y, -1, 1 );
	uii.Scissor( clip.pos.x, uii.vidHeight - (int)( clip.pos.y + clip.size.height ), clip.size.width, clip.size.height );
}

void UIWidget::UpdateUIElement( void ) {
}

float UIWidget::getTitleWidth( void ) {
	return m_font->getWidth( m_title.c_str(), -1 );
}

int UIWidget::getDirection( void ) {
	return m_direction;
}

float UIWidget::getTitleHeight( void ) {
	return m_font->getHeight();
}

void UIWidget::DrawTitle( float x, float y ) {
	m_font->setColor( m_foregroundColor );
	Print( m_font, x, y, m_title.c_str(), -1, m_fontAngle, m_fontSpacingX, m_fontSpacingY, 1, 1 );
}

bool UIWidget::CanActivate( void ) {
	UIWidget *widget;

	if ( m_allowactivate && !m_dying ) {
		widget = this;
		do {
			if ( !widget->getShow() ) {
				return false;
			}
			widget = widget->getParent();
		} while ( widget );

		return true;
	}

	return false;
}

bool UIWidget::IsActive( void ) {
	return uWinMan.ActiveControl() == this;
}

void UIWidget::InitializeCommandHandler( void ( *fcn )( const char *, void * ) ) {
	m_commandHandler = fcn;
}

void UIWidget::setFont( const char *which ) {
	if ( m_font ) {
		delete m_font;
	}

	m_font = new UIFont( which );
}

void UIWidget::setFontJustify( const char *horiz, const char *vert ) {
	if ( !Q_stricmp( "center", horiz ) ) {
		m_fontJustifyHoriz = JUSTIFY_CENTER;
	} else if ( !Q_stricmp( "left", horiz ) ) {
		m_fontJustifyHoriz = JUSTIFY_LEFT;
	} else if ( !Q_stricmp( "right", horiz ) ) {
		m_fontJustifyHoriz = JUSTIFY_RIGHT;
	}

	if ( !Q_stricmp( "top", vert ) ) {
		m_fontJustifyVert = JUSTIFY_TOP;
	} else if ( !Q_stricmp( "center", vert ) ) {
		m_fontJustifyVert = JUSTIFY_VCENTER;
	} else if ( !Q_stricmp( "bottom", vert ) ) {
		m_fontJustifyVert = JUSTIFY_BOTTOM;
	}
}

const char *UIWidget::getTitle( void ) {
	return m_title.c_str();
}


Event EV_Layout_BGFill( "bgfill", EV_DEFAULT, "ffff", "red green blue alpha", "Set a color to fill the entire background" );
Event EV_Layout_Fullscreen( "fullscreen", EV_DEFAULT, "b", "fullscreen", "Set container to be fullscreen.  This will disable the game rendering if it's active" );
Event EV_Layout_VidMode( "vidmode", EV_DEFAULT, "i", "vidmode", "Set container's vidmode to change to when it's active" );

CLASS_DECLARATION( UIWidget, UIWidgetContainer, NULL ) {
	{ &EV_Layout_BGFill, &UIWidgetContainer::SetBGFill },
	{ &EV_Layout_Fullscreen, &UIWidgetContainer::SetFullscreen },
	{ &EV_Layout_VidMode, &UIWidgetContainer::SetVidMode },
	{ NULL, NULL }
};

UIRect2D ( *UIRect2D_plusPoint )( const UIRect2D &, const UIPoint2D & ) = &operator+;
void UIWidgetContainer::Draw( void ) {
	uii.Set2DWindow( 0, 0, uii.vidWidth, uii.vidHeight, 0, uii.vidWidth, uii.vidHeight, 0, -1, 1 );
	uii.Scissor( 0, 0, uii.vidWidth, uii.vidHeight );

	if ( m_bgFill.a != 0 ) {
		DrawBox( 0, 0, uii.vidWidth, uii.vidHeight, m_bgFill, m_screenAlpha );
		UI_DrawPillarboxes();
	}

	set2D();
}

void UIWidgetContainer::Realign( void ) {
	AlignPosition();
}

bool UIWidget::getNoRescale( void ) {
	if ( !m_parent ) {
		return true;
	}

	if ( m_noRescale ) {
		return true;
	}

	if ( !m_parent->m_parent ) {
		return false;
	}

	return m_parent->getNoRescale();
}

float UIWidget::TransformPtX( float x ) {
	return getNoRescale() ? x : ( x - UI_GetWidthOffset() ) / UI_GetWidthScale();
}

float UIWidget::TransformPtY( float y ) {
	return getNoRescale() ? y : y / UI_GetHeightScale();
}


void UIWidget::FrameInitialized( void ) {
}

void UIWidget::UpdateData( void ) {
}

void UIWidget::CharEvent( int ch ) {
}

UIRect2D UIWidget::getFrame( void ) {
	return m_frame;
}

UISize2D UIWidget::getSize( void ) {
	return m_frame.size;
}

const char *UIWidget::getName( void ) {
	return m_name.c_str();
}

UIRect2D UIWidget::getClientFrame( void ) {
	return UIRect2D( UIPoint2D( 0, 0 ), m_frame.size );
}

void UIWidget::DrawPicStretched( float x, float y, float w, float h, float s1, float t1, float s2, float t2, int handle ) {
	if ( m_forceScissor || m_nonScaled ) {
		uii.DrawPicStretched( x, y, w, h, s1, t1, s2, t2, handle, m_nonScaled );
	} else {
		uii.DrawPicStretched( m_clippedFrame.pos.x + x, m_clippedFrame.pos.y + y, w, h, s1, t1, s2, t2, handle, 0 );
	}
}

void UIWidget::DrawPicTiled( float x, float y, float w, float h, int handle ) {
	if ( m_forceScissor || m_nonScaled ) {
		uii.DrawPicTiled( x, y, w, h, handle, m_nonScaled );
	} else {
		uii.DrawPicTiled( m_clippedFrame.pos.x + x, m_clippedFrame.pos.y + y, w, h, handle, 0 );
	}
}

UIWidget::UIWidget() : m_frame( 0, 0, 0, 0 ),
					   m_startingPos( 0, 0 ),
					   m_origin( 0, 0 ),
					   m_screenFrame( 0, 0, 0, 0 ),
					   m_screenOrigin( 0, 0 ),
					   m_clippedFrame( 0, 0, 0, 0 ),
					   m_clippedOrigin( 0, 0 ),
					   m_backgroundColor( 0, 0, 0, 1 ),
					   m_foregroundColor( 0, 0, 0, 1 ),
					   m_motionOrigin( 0, 0 ),
					   m_fontPos( 0, 0 ) {
	m_parent = NULL;
	m_backgroundColor = UGrey;
	m_foregroundColor = UWhite;
	UBorderColor bordercolor( UGrey );
	m_border_color = bordercolor;
	m_borderstyle = BORDER_INDENT;
	m_visible = true;
	m_enabled = true;
	m_allowactivate = false;
	m_indent = 10.0f;
	m_bottomIndent = 5.0f;
	m_commandHandler = NULL;
	m_font = NULL;
	m_material = NULL;
	m_hoverMaterial = NULL;
	m_mouseOver = false;
	m_direction = D_NONE;
	m_startDirection = D_NONE;
	m_motionType = MOTION_IN;
	m_fadeInTime = 0;
	m_alpha = 1.0f;
	m_motionTime = 0;
	m_align = 0;
	m_flags = 0;
	m_dying = false;
	m_motionStartTime = 0;
	m_orderNumber = 0;
	m_noInput = false;
	m_fontJustifyHoriz = JUSTIFY_CENTER;
	m_fontJustifyVert = JUSTIFY_VCENTER;
	m_fontAngle = 0;
	m_fontScale = 1.0f;
	m_fontSpacingX = 0;
	m_fontSpacingY = 0;
	m_staticShaderIndex = -1;
	m_noRescale = false;
	m_nonScaled = false;
	m_fontPos.x = -1.0f;
	m_fontPos.y = -1.0f;
	m_mouseEntered = 0;
	m_motionDelay = 0;
	m_fadeOverlay = 0;
	m_forceScissor = false;
	m_neverDraw = false;
	m_inverseAlpha = false;
	m_resetMotion = false;
	setFrame( UIRect2D( 6, 6, 100, 13 ) );
}

void UIWidget::AllowActivate( bool allow ) {
	m_allowactivate = allow;
}

bool UIWidget::SendSignal( Event &event ) {
	if ( uWinMan.IsDead() ) {
		return false;
	}

	return USignal::SendSignal( event );
}

void UIWidget::setForegroundColor( const UColor &color ) {
	m_foregroundColor = color;
}

void UIWidget::setBorderColor( const UBorderColor &color ) {
	m_border_color = color;
}

void UIWidget::setBorderStyle( int style ) {
	m_borderstyle = style;
}

UIWidget *UIWidget::getPrevSibling( UIWidget *widget ) {
	if ( m_parent ) {
		return m_parent->getPrevChild( widget );
	}

	return NULL;
}

const char *UIWidget::getLinkCvarName( void ) {
	if ( !m_cvarName.length() ) {
		return NULL;
	}

	return m_cvarName.c_str();
}

void UIWidget::setDirection( int direction ) {
	m_direction = direction;
	m_startDirection = direction;
}

float UIWidget::getMotionTime( void ) {
	return m_motionTime;
}

void UIWidget::setMotionTime( float time ) {
	m_motionTime = time;
}

void UIWidget::setMotionOrigin( float x, float y ) {
	m_motionOrigin.x = m_startingPos.x + x;
	m_motionOrigin.y = m_startingPos.y + y;
}

UColor UIWidget::getBackgroundColor( void ) {
	return m_backgroundColor;
}

void UIWidget::Draw( void ) {
}

void UIWidget::LayoutSize( Event *ev ) {
	LayoutRect( ev );
}

void UIWidget::OnSizeChanged( Event *ev ) {
}

void UIWidget::LayoutForceScissor( Event *ev ) {
	m_forceScissor = true;
}

void UIWidget::NoRescaleEvent( Event *ev ) {
	m_noRescale = true;
}

UIAutoScroll::UIAutoScroll() {
	m_scrollOffset = 0;
	m_scrollSpeed = 0.2f;
}

void UIAutoScroll::AddImageEvent( Event *ev ) {
	AutoScrollImage image;

	if ( ev->NumArgs() < 5 ) {
		return;
	}

	image.m_material = NULL;
	image.m_shaderName = ev->GetString( 1 );
	image.m_x = ev->GetFloat( 2 );
	image.m_line = m_lines.NumObjects() + ev->GetFloat( 3 );
	image.m_width = ev->GetFloat( 4 );
	image.m_height = ev->GetFloat( 5 );
	image.m_fade = m_lines.NumObjects() > 0;
	m_images.AddObject( image );
}

Event EV_UIAutoScroll_LoadFile( "loadfile", EV_DEFAULT, "s", "filename", "Loads the given text file and displays." );

Event EV_UIAutoScroll_AddLine
	(
	"addline",
	EV_DEFAULT,
	"s",
	"string",
	"Adds a string to auto scrolling list."
	);

Event EV_UIAutoScroll_AddImage
	(
	"addimage",
	EV_DEFAULT,
	"sffff",
	"shader xpos line width height",
	"Adds an image to auto scrolling list."
	);

Event EV_UIAutoScroll_ClearList
	(
	"clearlist",
	EV_DEFAULT,
	NULL,
	NULL,
	"Clears list."
	);

Event EV_UIAutoScroll_ScrollSpeed( "scrollspeed", EV_DEFAULT, "f", "speed", "Sets scroll speed in lines per second." );

Event EV_UIAutoScroll_ResetScroll( "resetscroll", EV_DEFAULT, NULL, NULL, "Resets scrolling to top of list." );

CLASS_DECLARATION( UIWidget, UIAutoScroll, NULL ) {
	{ &EV_UIAutoScroll_LoadFile, &UIAutoScroll::LoadFileEvent },
	{ &EV_UIAutoScroll_AddLine, &UIAutoScroll::AddLineEvent },
	{ &EV_UIAutoScroll_ClearList, &UIAutoScroll::ClearListEvent },
	{ &EV_UIAutoScroll_ScrollSpeed, &UIAutoScroll::ScrollSpeedEvent },
	{ &EV_UIAutoScroll_ResetScroll, &UIAutoScroll::ResetScroll },
	{ &EV_UIAutoScroll_AddImage, &UIAutoScroll::AddImageEvent },
	{ NULL, NULL }
};
void UIAutoScroll::LoadFileEvent( Event *ev ) {
}

void DrawBox( const UIRect2D &rect, const UColor &color, float alpha, bool nonscaled ) {
	::DrawBox( rect.pos.x, rect.pos.y, rect.size.width, rect.size.height, color, alpha, nonscaled );
}

void Draw3DBox( const UIRect2D &rect, bool indent, const UBorderColor &color, float alpha, bool nonscaled ) {
	::Draw3DBox( rect.pos.x, rect.pos.y, rect.size.width, rect.size.height, indent, color, alpha, nonscaled );
}


void UIWidget::LayoutOrderNumber( Event *ev ) {
	m_orderNumber = ev->GetInteger( 1 );
}

void UIWidget::LayoutGroupId( Event *ev ) {
	m_groupId = ev->GetString( 1 );
}

void UIWidget::LayoutFadeIn( Event *ev ) {
	float time;

	time = ev->GetFloat( 1 );
	m_fadeInTime = time;
	if ( m_motionTime == 0 ) {
		setMotionTime( time );
	}
}

void UIWidget::LayoutFadeOverlay( Event *ev ) {
	setFadeOverlay( ev->GetFloat( 1 ) );
}

void UIWidget::LayoutClickSound( Event *ev ) {
	m_clickSound = ev->GetString( 1 );
	uii.RegisterSound( m_clickSound.c_str() );
}

void UIWidget::LayoutStopSound( Event *ev ) {
	m_stopSound = ev->GetString( 1 );
	uii.RegisterSound( m_stopSound.c_str() );
}

void UIWidget::LayoutStretch( Event *ev ) {
	str stretch = ev->GetString( 1 );

	if ( !Q_stricmp( stretch, "vertical" ) ) {
		m_flags |= WF_STRETCH_VERTICAL;
	} else if ( !Q_stricmp( stretch, "horizontal" ) ) {
		m_flags |= WF_STRETCH_HORIZONTAL;
	} else if ( !Q_stricmp( stretch, "both" ) ) {
		m_flags |= ( WF_STRETCH_VERTICAL | WF_STRETCH_HORIZONTAL );
	}

	m_flags |= ( WF_NOPARENTCLIP | WF_NOPARENTADJUST );
}

void UIWidget::LayoutInitData( Event *ev ) {
	if ( m_cvarName.length() ) {
		uii.Cvar_Set( m_cvarName.c_str(), ev->GetString( 1 ) );
	}
}

void UIWidget::LayoutDirection( Event *ev ) {
	str dir = ev->GetString( 1 );

	if ( !Q_stricmp( dir, "from_bottom" ) ) {
		setDirection( D_FROM_BOTTOM );
	} else if ( !Q_stricmp( dir, "from_top" ) ) {
		setDirection( D_FROM_TOP );
	} else if ( !Q_stricmp( dir, "from_left" ) ) {
		setDirection( D_FROM_LEFT );
	} else if ( !Q_stricmp( dir, "from_right" ) ) {
		setDirection( D_FROM_RIGHT );
	} else if ( !Q_stricmp( dir, "from_point" ) ) {
		setDirection( D_FROM_POINT );
	} else {
		setDirection( D_NONE );
	}

	if ( ev->NumArgs() > 1 ) {
		setMotionTime( ev->GetFloat( 2 ) );
	}

	if ( ev->NumArgs() > 3 ) {
		setMotionOrigin( ev->GetFloat( 3 ), ev->GetFloat( 4 ) );
	}

	m_flags |= WF_NOPARENTCLIP;
}

void UIWidget::LayoutAlign( Event *ev ) {
	int i;

	for ( i = 1; i <= ev->NumArgs(); i++ ) {
		str side = ev->GetString( i );

		if ( !Q_stricmp( side, "left" ) ) {
			m_align |= WA_LEFT;
		} else if ( !Q_stricmp( side, "right" ) ) {
			m_align |= WA_RIGHT;
		} else if ( !Q_stricmp( side, "top" ) ) {
			m_align |= WA_TOP;
		} else if ( !Q_stricmp( side, "bottom" ) ) {
			m_align |= WA_BOTTOM;
		} else if ( !Q_stricmp( side, "centerx" ) ) {
			m_align |= WA_CENTERX;
		} else if ( !Q_stricmp( side, "centery" ) ) {
			m_align |= WA_CENTERY;
		}
	}

	if ( !isSubclassOf( UIWidgetContainer ) ) {
		m_flags |= ( WF_NOPARENTCLIP | WF_NOPARENTADJUST );
	}
}

void UIWidget::LayoutMotionDelay( Event *ev ) {
	if ( ev->NumArgs() >= 1 ) {
		setMotionDelay( ev->GetFloat( 1 ) );
	}
}

void UIWidget::LayoutLinkCvar( Event *ev ) {
	LinkCvar( ev->GetString( 1 ) );
}

void UIWidget::LayoutTriggerWait( Event *ev ) {
	int i;

	for ( i = 1; i <= m_waitCommands.NumObjects(); i++ ) {
		m_waitCommands.ObjectAt( i )->m_executeTime = m_waitCommands.ObjectAt( i )->m_delay + uii.GetRealTime();
	}
}

void UIWidget::LayoutShowCvar( Event *ev ) {
	str         cvar = ev->GetString( 1 );
	const char *value;

	if ( cvar.length() ) {
		value = uii.Cvar_Get( cvar.c_str(), "0" );
		if ( value ) {
			bool visible = atoi( value ) != 0;

			setShow( visible );
		}
	}
}

void UIWidget::LayoutFont( Event *ev ) {
	setFont( ev->GetString( 1 ) );
}

void UIWidget::LayoutFontJustify( Event *ev ) {
	setFontJustify( ev->GetString( 1 ), ev->GetString( 2 ) );
}

void UIWidget::LayoutFontAngle( Event *ev ) {
	if ( ev->NumArgs() >= 1 ) {
		setFontAngle( ev->GetFloat( 1 ) );
	}
}

void UIWidget::LayoutFontScale( Event *ev ) {
	if ( ev->NumArgs() >= 1 ) {
		setFontScale( ev->GetFloat( 1 ) );
	}
}

void UIWidget::LayoutFontSpacing( Event *ev ) {
	if ( ev->NumArgs() > 1 ) {
		setFontSpacing( ev->GetFloat( 1 ), ev->GetFloat( 2 ) );
	} else {
		setFontSpacing( ev->GetFloat( 1 ), 0 );
	}
}

void UIWidget::LayoutFontPos( Event *ev ) {
	if ( ev->NumArgs() > 1 ) {
		setFontPos( ev->GetFloat( 1 ), ev->GetFloat( 2 ) );
	}
}

void UIWidget::LayoutBorderColor( Event *ev ) {
	UBorderColor color( UColor( ev->GetFloat( 1 ), ev->GetFloat( 2 ), ev->GetFloat( 3 ), ev->GetFloat( 4 ) ) );

	setBorderColor( color );
}

void UIWidget::LayoutBgColor( Event *ev ) {
	setBackgroundColor( UColor( ev->GetFloat( 1 ), ev->GetFloat( 2 ), ev->GetFloat( 3 ), ev->GetFloat( 4 ) ), true );
}

void UIWidget::LayoutFgColor( Event *ev ) {
	setForegroundColor( UColor( ev->GetFloat( 1 ), ev->GetFloat( 2 ), ev->GetFloat( 3 ), ev->GetFloat( 4 ) ) );
}

void UIWidget::LayoutBorderStyle( Event *ev ) {
	str style;

	style = ev->GetString( 1 );
	if ( !Q_stricmp( style, "NONE" ) ) {
		setBorderStyle( BORDER_NONE );
	} else if ( !Q_stricmp( style, "3D_BORDER" ) ) {
		setBorderStyle( BORDER_3D );
	} else if ( !Q_stricmp( style, "INDENT_BORDER" ) ) {
		setBorderStyle( BORDER_INDENT );
	}
}

void UIWidget::LayoutShader( Event *ev ) {
	m_material = uWinMan.RegisterShader( ev->GetString( 1 ) );
	m_flags &= ~WF_TILESHADER;
}

void UIWidget::LayoutTileShader( Event *ev ) {
	m_material = uWinMan.RegisterShader( ev->GetString( 1 ) );
	m_flags |= WF_TILESHADER;
}

void UIWidget::LayoutHoverShader( Event *ev ) {
	setHoverShader( uWinMan.RegisterShader( ev->GetString( 1 ) ) );
}

void UIWidget::LayoutStaticShader( Event *ev ) {
	const char *shader;

	shader = ev->GetString( 2 );
	m_staticShaderIndex = ev->GetInteger( 1 );
	m_staticShaderName = shader;
}

void UIWidget::LayoutAliasCache( Event *ev ) {
	str args;
	str path;
	int i;

	if ( ev->NumArgs() < 2 ) {
		return;
	}

	for ( i = 3; i <= ev->NumArgs(); i++ ) {
		args.append( ev->GetToken( i ) );
		args.append( " " );
	}

	path = ev->GetString( 2 );
	uii.Alias_Add( ev->GetString( 1 ), path.c_str(), args.c_str() );
	if ( strstr( path.c_str(), ".wav" ) || strstr( path.c_str(), ".mp3" ) ) {
		uii.RegisterSound( path.c_str() );
	}
}

void UIWidget::LayoutHighlightTextWidget( Event *ev ) {
	if ( ev->NumArgs() == 1 ) {
		m_highlightTextWidget = ev->GetString( 1 );
	}
}

UIWidget::~UIWidget( void ) {
	int       i;
	UIWidget *child;
	UIKeyCmd *cmd;
	str      *text;

	m_dying = true;
	if ( IsActive() ) {
		uWinMan.DeactivateCurrentSmart();
	}

	for ( i = m_children.NumObjects(); i > 0; i-- ) {
		child = m_children.ObjectAt( i );
		if ( child ) {
			delete child;
		}
	}

	for ( i = m_keyCommands.NumObjects(); i > 0; i-- ) {
		cmd = m_keyCommands.ObjectAt( i );
		if ( cmd ) {
			delete cmd;
		}
	}

	for ( i = m_waitCommands.NumObjects(); i > 0; i-- ) {
		cmd = m_waitCommands.ObjectAt( i );
		if ( cmd ) {
			delete cmd;
		}
	}

	for ( i = m_showCommands.NumObjects(); i > 0; i-- ) {
		text = m_showCommands.ObjectAt( i );
		if ( text ) {
			delete text;
		}
	}

	if ( m_parent ) {
		m_parent->removeChild( this );
	}

	if ( m_font ) {
		delete m_font;
		m_font = NULL;
	}

	SendSignal( W_Destroyed );
}

void UIWidget::Shutdown( void ) {
	UIWidget *child;
	int       i;

	if ( IsActive() ) {
		uWinMan.DeactivateCurrentSmart();
	}

	for ( i = m_children.NumObjects(); i > 0; i-- ) {
		child = m_children.ObjectAt( i );
		child->Shutdown();
		delete child;
	}

	if ( m_font ) {
		delete m_font;
		m_font = NULL;
	}
}

UIWidget *UIWidget::getFirstChild( void ) {
	if ( m_children.NumObjects() > 0 ) {
		return m_children.ObjectAt( 1 );
	}

	return NULL;
}

UIWidget *UIWidget::getNextChild( UIWidget *widget ) {
	int index;

	index = m_children.IndexOfObject( widget );
	if ( !index ) {
		return NULL;
	}

	if ( index == m_children.NumObjects() ) {
		return NULL;
	}

	return m_children.ObjectAt( index + 1 );
}

UIWidget *UIWidget::getPrevChild( UIWidget *widget ) {
	int index;

	if ( widget ) {
		index = m_children.IndexOfObject( widget );
	} else {
		index = m_children.NumObjects();
	}

	if ( index <= 1 ) {
		return NULL;
	}

	return m_children.ObjectAt( index - 1 );
}

UIWidget *UIWidget::getPrevSibling( void ) {
	if ( m_parent ) {
		return m_parent->getPrevChild( this );
	}

	return NULL;
}

UIWidget *UIWidget::getLastSibling( void ) {
	UIWidget *widget;

	if ( !m_parent ) {
		return NULL;
	}

	if ( !m_parent->m_children.NumObjects() ) {
		return NULL;
	}

	widget = m_parent->m_children.ObjectAt( m_parent->m_children.NumObjects() );
	if ( widget == this ) {
		return widget->getPrevSibling();
	}

	return widget;
}

UIWidget *UIWidget::findSibling( str name ) {
	UIWidget *widget;

	for ( widget = getLastSibling(); widget; widget = getPrevSibling( widget ) ) {
		if ( widget->getName() == name ) {
			return widget;
		}
	}

	return NULL;
}

void UIWidget::Enable( void ) {
	int i;
	int num;

	CancelEventsOfType( EV_Widget_Hide );
	setShow( true );
	m_enabled = true;

	num = m_children.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		m_children.ObjectAt( i )->Enable();
	}
}

void UIWidget::Disable( void ) {
	int i;
	int num;

	if ( m_enabled && !m_dying ) {
		PostEvent( EV_Widget_Hide, 0 );
		m_enabled = false;

		num = m_children.NumObjects();
		for ( i = 1; i <= num; i++ ) {
			m_children.ObjectAt( i )->Disable();
		}
	}
}

void UIWidget::EnableEvent( Event *ev ) {
	Enable();
}

void UIWidget::DisableEvent( Event *ev ) {
	Disable();
}

void UIWidget::AllowActivateEvent( Event *ev ) {
	if ( ev->NumArgs() >= 1 ) {
		if ( !Q_stricmp( ev->GetString( 1 ), "true" ) ) {
			AllowActivate( true );
		} else {
			AllowActivate( false );
		}
	}
}

bool UIWidget::addChild( UIWidget *child ) {
	if ( !child ) {
		return false;
	}

	if ( m_children.ObjectInList( child ) ) {
		return false;
	}

	m_children.AddObject( child );
	if ( m_children.NumObjects() != 1 ) {
		if ( ( m_children.ObjectAt( m_children.NumObjects() - 1 )->m_flags ^ child->m_flags ) & ( WF_ALWAYS_BOTTOM | WF_ALWAYS_TOP ) ) {
			ArrangeWidgetList( &m_children );
		}
	}

	return true;
}

void UIWidget::setParent( UIWidget *parent ) {
	if ( m_parent ) {
		m_parent->removeChild( this );
	}

	m_parent = parent;
	if ( parent ) {
		parent->addChild( this );
	}

	PropogateCoordinateSystem();
}

UIWidgetContainer::UIWidgetContainer() : m_bgFill( 0, 0, 0, 1 ) {
	m_bgFill.a = 0;
	m_fullscreen = 0;
	m_vidMode = -1;
	m_currentOrderNumber = 0;
	m_maxOrderNumber = 0;
	m_controller = false;
	AllowActivate( false );
	m_noRescale = false;
}

void UIWidget::BringToFront( void ) {
	Container<UIWidget *> *list;
	UIWidget              *widget;

	list = &m_parent->m_children;
	widget = this;
	if ( list->NumObjects() > 1 && list->ObjectAt( list->NumObjects() ) != this ) {
		list->RemoveObject( widget );
		list->AddObject( widget );
		if ( ( list->ObjectAt( list->NumObjects() - 1 )->m_flags & ( WF_ALWAYS_BOTTOM | WF_ALWAYS_TOP ) ) != ( m_flags & ( WF_ALWAYS_BOTTOM | WF_ALWAYS_TOP ) ) ) {
			ArrangeWidgetList( list );
		}
	}
}

void UIWidget::BringToFrontPropogated( void ) {
	UIWidget *widget;

	for ( widget = this; widget->getParent(); widget = widget->getParent() ) {
		widget->BringToFront();
	}
}

void UIWidget::setAlwaysOnBottom( bool always ) {
	if ( ( (unsigned char)( (unsigned int)m_flags >> 4 ) & 1 ) != always ) {
		if ( always ) {
			m_flags &= ~WF_ALWAYS_TOP;
			m_flags |= WF_ALWAYS_BOTTOM;
		} else {
			m_flags &= ~WF_ALWAYS_BOTTOM;
		}

		if ( m_parent ) {
			ArrangeWidgetList( &m_parent->m_children );
		}
	}
}

void UIWidget::setAlwaysOnTop( bool always ) {
	if ( ( (unsigned char)( (unsigned int)m_flags >> 5 ) & 1 ) != always ) {
		if ( always ) {
			m_flags &= ~WF_ALWAYS_BOTTOM;
			m_flags |= WF_ALWAYS_TOP;
		} else {
			m_flags &= ~WF_ALWAYS_TOP;
		}

		if ( m_parent ) {
			ArrangeWidgetList( &m_parent->m_children );
		}
	}
}

void UIAutoScroll::AddLineEvent( Event *ev ) {
	if ( ev->NumArgs() >= 1 ) {
		m_lines.AddObject( str( ev->GetString( 1 ) ) );
	}
}

void UIAutoScroll::ClearListEvent( Event *ev ) {
	m_lines.Resize( 0 );
}

void UIWidget::InitFrame( UIWidget *parent, float x, float y, float w, float h, int border, const char *font ) {
	if ( border != -1 ) {
		setBorderStyle( border );
	}

	setFrame( UIRect2D( x, y, w, h ) );
	if ( parent ) {
		setParent( parent );
	} else if ( this != &uWinMan ) {
		setParent( &uWinMan );
	}

	m_startingPos = m_frame.pos;
	setFont( font );
	FrameInitialized();
}

UIWidget *UIWidget::FindResponder( const UIPoint2D &pos ) {
	UIPoint2D pt( 0, 0 );
	UIWidget *widget;
	UIWidget *responder;
	int       i;

	if ( !m_visible || m_noInput ) {
		return NULL;
	}

	pt.x = TransformPtX( pos.x );
	pt.y = TransformPtY( pos.y );
	if ( m_clippedFrame.contains( pt ) ) {
		for ( i = m_children.NumObjects(); i > 0; i-- ) {
			widget = m_children.ObjectAt( i );
			responder = widget->FindResponder( pos );
			if ( responder ) {
				return responder;
			}
		}

		return this;
	}

	return NULL;
}

UBorderColor UIWidget::getBorderColor( void ) {
	return m_border_color;
}

bool UIWidget::removeChild( UIWidget *child ) {
	int index;

	if ( !child ) {
		return false;
	}

	if ( !m_children.ObjectInList( child ) ) {
		return false;
	}

	index = m_children.IndexOfObject( child );
	m_children.ObjectAt( index ) = NULL;
	m_children.RemoveObjectAt( index );
	return true;
}

void UIWidget::PropogateCoordinateSystem( void ) {
	int       i;
	int       num;
	UIWidget *parent;

	parent = m_parent;

	if ( parent && !( m_flags & WF_NOPARENTADJUST ) ) {
		m_screenFrame.pos = m_frame.pos + parent->m_screenOrigin;
		m_screenFrame.size = m_frame.size;
		m_screenOrigin = m_screenFrame.pos - m_origin;
		m_clippedOrigin.x = -m_origin.x;
		m_clippedOrigin.y = -m_origin.y;
		memcpy( &m_clippedFrame, &m_screenFrame, sizeof( m_clippedFrame ) );
	} else {
		memcpy( &m_screenFrame, &m_frame, sizeof( m_screenFrame ) );
		m_screenOrigin.x = m_origin.x;
		m_screenOrigin.y = m_origin.y;
		m_clippedOrigin.x = m_origin.x;
		m_clippedOrigin.y = m_origin.y;
		memcpy( &m_clippedFrame, &m_frame, sizeof( m_clippedFrame ) );
	}

	if ( parent && !( m_flags & WF_NOPARENTCLIP ) ) {
		if ( m_clippedFrame.pos.x < parent->m_clippedFrame.pos.x ) {
			m_clippedFrame.size.width -= ( parent->m_clippedFrame.pos.x - m_clippedFrame.pos.x );
			if ( m_clippedFrame.size.width < 0 ) {
				m_clippedFrame.size.width = 0;
			}
			m_clippedFrame.pos.x = parent->m_clippedFrame.pos.x;
		}

		if ( m_clippedFrame.pos.y < parent->m_clippedFrame.pos.y ) {
			m_clippedFrame.size.height -= ( parent->m_clippedFrame.pos.y - m_clippedFrame.pos.y );
			if ( m_clippedFrame.size.height < 0 ) {
				m_clippedFrame.size.height = 0;
			}
			m_clippedFrame.pos.y = parent->m_clippedFrame.pos.y;
		}

		if ( m_clippedFrame.pos.x + m_clippedFrame.size.width > parent->m_clippedFrame.pos.x + parent->m_clippedFrame.size.width ) {
			m_clippedFrame.size.width = parent->m_clippedFrame.pos.x + parent->m_clippedFrame.size.width - m_clippedFrame.pos.x;
			if ( m_clippedFrame.size.width < 0 ) {
				m_clippedFrame.size.width = 0;
			}
		}

		if ( m_clippedFrame.pos.y + m_clippedFrame.size.height > parent->m_clippedFrame.pos.y + parent->m_clippedFrame.size.height ) {
			m_clippedFrame.size.height = parent->m_clippedFrame.pos.y + parent->m_clippedFrame.size.height - m_clippedFrame.pos.y;
			if ( m_clippedFrame.size.height < 0 ) {
				m_clippedFrame.size.height = 0;
			}
		}
	}

	num = m_children.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		m_children.ObjectAt( i )->PropogateCoordinateSystem();
	}
}

void UIWidget::setSize( const UISize2D &size ) {
	if ( ( m_frame.size.width != size.width ) || ( m_frame.size.height != size.height ) ) {
		m_frame.size = size;
		PropogateCoordinateSystem();
		SendSignal( W_SizeChanged );
	}
}

void UIWidget::setFrame( const UIRect2D &rect ) {
	bool sizechanged = false;

	if ( ( m_frame.size.width != rect.size.width ) || ( m_frame.size.height != rect.size.height ) ) {
		sizechanged = true;
	}

	m_frame.pos = rect.pos;
	m_frame.size = rect.size;
	PropogateCoordinateSystem();
	SendSignal( W_FrameChanged );
	if ( sizechanged ) {
		SendSignal( W_SizeChanged );
	}
}

void UIWidget::setOrigin( const UIPoint2D &origin ) {
	if ( m_origin != origin ) {
		m_origin = origin;
		PropogateCoordinateSystem();
	}
}

void UIWidget::DrawBox( const UIRect2D &r, const UColor &color, float alpha ) {
	if ( m_forceScissor || m_nonScaled ) {
		::DrawBox( r, color, alpha, m_nonScaled );
	} else {
		::DrawBox( UIRect2D( m_clippedFrame.pos.x + r.pos.x, m_clippedFrame.pos.y + r.pos.y, r.size.width, r.size.height ), color, alpha, false );
	}
}

void UIWidget::Draw3DBox( const UIRect2D &rect, bool indent, const UBorderColor &color, float alpha ) {
	if ( m_forceScissor || m_nonScaled ) {
		::Draw3DBox( rect, indent, color, alpha, m_nonScaled );
	} else {
		::Draw3DBox( UIRect2D( m_clippedFrame.pos.x + rect.pos.x, m_clippedFrame.pos.y + rect.pos.y, rect.size.width, rect.size.height ),
			indent, color, alpha, false );
	}
}

int UIWidget::KeyEvent( int key, int time ) {
	int i;

	for ( i = 1; i <= m_keyCommands.NumObjects(); i++ ) {
		if ( key == m_keyCommands.ObjectAt( i )->m_key ) {
			uii.Cbuf_AddText( m_keyCommands.ObjectAt( i )->m_command.c_str() );
			return 1;
		}
	}

	return 0;
}

void UIWidget::setName( str name ) {
	m_name = name;
}

void UIWidget::LinkCvar( str cvarname ) {
	m_cvarName = cvarname;
}

void UIWidget::LinkCommand( str text ) {
	m_command = text;
	m_command.append( " \n" );
}

void UIWidget::LinkMouseEnterCmd( str text ) {
	m_mouseEnterCmd = text;
	m_mouseEnterCmd.append( " \n" );
}

void UIWidget::LinkMouseExitCmd( str text ) {
	m_mouseExitCmd = text;
	m_mouseExitCmd.append( " \n" );
}

void UIWidget::setTitle( str title ) {
	m_title = title;
	if ( strstr( m_title.c_str(), "Loschen" ) ) {
		m_title = "Löschen";
	}
}

UIWidget *UIWidget::FindWidget( str name ) {
	int       i;
	int       num;
	UIWidget *widget;

	num = m_children.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		widget = m_children.ObjectAt( i );
		if ( widget->getName() == name ) {
			return widget;
		}

		widget = widget->FindWidget( name );
		if ( widget ) {
			return widget;
		}
	}

	return NULL;
}

UIWidget *UIWidgetContainer::SetActiveWidgetOrderNum( int num ) {
	UIWidget *active;
	UIWidget *widget;
	int       i;

	active = NULL;
	for ( i = 1; i <= m_children.NumObjects(); i++ ) {
		widget = m_children.ObjectAt( i );
		if ( widget->m_orderNumber == num ) {
			uWinMan.ActivateControl( widget );
			active = widget;
		} else {
			widget->m_mouseOver = false;
		}
	}

	return active;
}

void UIWidgetContainer::SetActiveWidgetOrderNum( UIWidget *widget ) {
	UIWidget *child;
	int       i;

	for ( i = 1; i <= m_children.NumObjects(); i++ ) {
		child = m_children.ObjectAt( i );
		if ( widget == child ) {
			m_currentOrderNumber = child->m_orderNumber;
		}
	}
}

UIWidget *UIWidgetContainer::GetNextWidgetInOrder( void ) {
	UIWidget *widget;
	int       i;

	if ( !m_maxOrderNumber ) {
		for ( i = 1; i <= m_children.NumObjects(); i++ ) {
			if ( m_children.ObjectAt( i )->m_orderNumber ) {
				m_maxOrderNumber++;
			}
		}
	}

	m_currentOrderNumber++;
	if ( m_currentOrderNumber > m_maxOrderNumber ) {
		m_currentOrderNumber = 1;
	}

	for ( i = 1; i <= m_children.NumObjects(); i++ ) {
		widget = m_children.ObjectAt( i );
		if ( widget->m_orderNumber == m_currentOrderNumber ) {
			return widget;
		}
	}

	return NULL;
}

UIWidget *UIWidgetContainer::GetPrevWidgetInOrder( void ) {
	UIWidget *widget;
	int       i;

	if ( !m_maxOrderNumber ) {
		for ( i = 1; i <= m_children.NumObjects(); i++ ) {
			widget = m_children.ObjectAt( i );
			if ( widget->m_orderNumber ) {
				m_maxOrderNumber++;
			}
		}
	}

	m_currentOrderNumber--;
	if ( m_currentOrderNumber < 1 ) {
		m_currentOrderNumber = m_maxOrderNumber;
	}

	for ( i = 1; i <= m_children.NumObjects(); i++ ) {
		widget = m_children.ObjectAt( i );
		if ( widget->m_orderNumber == m_currentOrderNumber ) {
			return widget;
		}
	}

	return NULL;
}

void UIWidgetContainer::SetBGFill( Event *ev ) {
	m_bgFill.r = ev->GetFloat( 1 );
	m_bgFill.g = ev->GetFloat( 2 );
	m_bgFill.b = ev->GetFloat( 3 );
	m_bgFill.a = ev->GetFloat( 4 );
}

void UIWidgetContainer::SetFullscreen( Event *ev ) {
	m_fullscreen = ev->GetInteger( 1 ) != 0;
}

void UIWidgetContainer::SetVidMode( Event *ev ) {
	m_vidMode = ev->GetInteger( 1 );
}

void UIWidgetContainer::AlignPosition( void ) {
	if ( m_align & WA_RIGHT ) {
		m_frame.pos.x = 640.0 - m_frame.size.width;
	} else if ( m_align & WA_LEFT ) {
		m_frame.pos.x = 0;
	} else {
		m_frame.pos.x = ( 640.0 - m_frame.size.width ) * 0.5;
	}

	if ( m_align & WA_BOTTOM ) {
		m_frame.pos.y = 480.0 - m_frame.size.height;
	} else if ( m_align & WA_TOP ) {
		m_frame.pos.y = 0;
	} else {
		m_frame.pos.y = ( 480.0 - m_frame.size.height ) * 0.5;
	}

	UIRect2D frame( m_frame.pos, m_frame.size );

	setFrame( frame );
	m_startingPos = m_frame.pos;
}

UIWidget *UIWidget::IsThisOrChildActive( void ) {
	UIWidget *child;
	int       i;

	if ( IsActive() ) {
		return this;
	}

	for ( i = 1; i <= m_children.NumObjects(); i++ ) {
		child = m_children.ObjectAt( i );
		if ( child->IsThisOrChildActive() ) {
			return child;
		}
	}

	return NULL;
}

UIPoint2D UIWidget::MouseEventToClientPoint( Event *ev ) {
	UIPoint2D point( 0, 0 );

	point.x = ev->GetFloat( 1 );
	point.y = ev->GetFloat( 2 );
	point -= m_screenFrame.pos;

	return point;
}

void UIWidget::ExecuteShowCommands( void ) {
	int i;

	for ( i = 1; i <= m_showCommands.NumObjects(); i++ ) {
		uii.Cbuf_AddText( m_showCommands.ObjectAt( i )->c_str() );
	}
}

void UIWidget::ExecuteHideCommands( void ) {
	int i;

	for ( i = 1; i <= m_hideCommands.NumObjects(); i++ ) {
		uii.Cbuf_AddText( m_hideCommands.ObjectAt( i )->c_str() );
	}
}

void UIAutoScroll::ResetScroll( Event *ev ) {
	float lines;

	if ( ev->NumArgs() > 0 ) {
		lines = ev->GetFloat( 1 );
		m_scrollOffset = -( lines * ( m_font->getHeight() + m_fontSpacingY ) );
	} else {
		m_scrollOffset = 0;
	}
}

void UIAutoScroll::Draw( void ) {
	int              i;
	float            x;
	float            y;
	float            fade;
	float            lineheight;
	float            step;
	float            color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	AutoScrollImage *image;

	lineheight = m_font->getHeight() + m_fontSpacingY;
	step = uii.GetFrameTime() / 1000.0 * m_scrollSpeed * lineheight;
	m_scrollOffset -= step;

	for ( i = 1; i <= m_images.NumObjects(); i++ ) {
		image = &m_images.ObjectAt( i );
		y = image->m_line * lineheight + m_scrollOffset;
		x = image->m_x;
		color[3] = 1.0f;

		if ( image->m_fade ) {
			fade = y / 40.0;
			fade = min( 1.0f, max( 0.0f, fade ) );
			if ( fade < 1.0f ) {
				color[3] = fade;
			}

			fade = ( m_frame.size.height - ( y + image->m_height ) ) / 40.0;
			fade = min( 1.0f, max( 0.0f, fade ) );
			if ( fade < 1.0f ) {
				color[3] = fade;
			}
		}

		uii.SetColor( color );

		if ( !image->m_material ) {
			image->m_material = uWinMan.RegisterShader( image->m_shaderName );
			if ( !image->m_material ) {
				continue;
			}
		}

		DrawPicStretched( x, y, image->m_width, image->m_height, 0.0f, 0.0f, 1.0f, 1.0f, image->m_material->hMat );
	}

	for ( y = m_scrollOffset, i = 1; y < m_frame.size.height; y += lineheight, i++ ) {
		if ( i > m_lines.NumObjects() ) {
			break;
		}

		if ( y < -lineheight ) {
			continue;
		}

		m_foregroundColor.a = 1.0f;
		fade = y / 40.0;
		fade = min( 1.0f, max( 0.0f, fade ) );
		if ( fade < 1.0f ) {
			m_foregroundColor.a = fade;
		}

		fade = ( m_frame.size.height - ( y + lineheight ) ) / 40.0;
		fade = min( 1.0f, max( 0.0f, fade ) );
		if ( fade < 1.0f ) {
			m_foregroundColor.a = fade;
		}

		m_font->setColor( m_foregroundColor );
		UIRect2D rect( 0.0f, y, m_frame.size.width, lineheight );
		if ( m_fontPos.x != -1.0f ) {
			Print( m_font, m_fontPos.x, m_fontPos.y, m_lines.ObjectAt( i ).c_str(), -1, m_fontAngle, m_fontSpacingX, m_fontSpacingY, 1.0f, 1.0f );
		} else {
			PrintJustified( m_font, rect, m_fontJustifyHoriz, m_fontJustifyVert, m_lines.ObjectAt( i ).c_str(), m_fontAngle, m_fontSpacingX, m_fontSpacingY, 1.0f, 1.0f );
		}
	}
}

void UIAutoScroll::ScrollSpeedEvent( Event *ev ) {
	if ( ev->NumArgs() >= 1 ) {
		m_scrollSpeed = ev->GetFloat( 1 );
	}
}

void UIWidget::LayoutStuffCommand( Event *ev ) {
	LinkCommand( ev->GetString( 1 ) );
}

void UIWidget::LayoutMouseEnterCmd( Event *ev ) {
	LinkMouseEnterCmd( ev->GetString( 1 ) );
}

void UIWidget::LayoutMouseExitCmd( Event *ev ) {
	LinkMouseExitCmd( ev->GetString( 1 ) );
}

void UIWidget::LayoutRect( Event *ev ) {
	if ( ev->NumArgs() == 4 ) {
		UIPoint2D pos( ev->GetFloat( 1 ), ev->GetFloat( 2 ) );
		UISize2D  size( ev->GetFloat( 3 ), ev->GetFloat( 4 ) );

		setFrame( UIRect2D( pos, size ) );
		m_startingPos = pos;
	}
}

void UIWidget::LayoutName( Event *ev ) {
	setName( ev->GetString( 1 ) );
}

void UIWidget::LayoutTitle( Event *ev ) {
	str title;
	int i;

	for ( i = 0; i < ev->NumArgs(); i++ ) {
		title.append( ev->GetString( i + 1 ) );
		title.append( " " );
	}

	setTitle( title );
}

void UIWidget::AlignPosition( void ) {
	UIRect2D frame;

	if ( m_flags & WF_STRETCH_VERTICAL ) {
		m_frame.pos.y = 0;
		m_frame.size.height = uii.vidHeight;
	}

	if ( m_flags & WF_STRETCH_HORIZONTAL ) {
		m_frame.pos.x = 0;
		m_frame.size.width = uii.vidWidth;
	}

	if ( m_align & WA_CENTERX ) {
		m_frame.pos.x = uii.vidWidth * 0.5 - m_frame.size.width * 0.5;
	}

	if ( m_align & WA_RIGHT ) {
		m_frame.pos.x = uii.vidWidth - m_frame.size.width;
	} else if ( m_align & WA_LEFT ) {
		m_frame.pos.x = 0;
	}

	if ( m_align & WA_CENTERY ) {
		m_frame.pos.y = uii.vidHeight * 0.5 - m_frame.size.height * 0.5;
	}

	if ( m_align & WA_BOTTOM ) {
		m_frame.pos.y = uii.vidHeight - m_frame.size.height;
	} else if ( m_align & WA_TOP ) {
		m_frame.pos.y = 0;
	}

	frame = m_frame;
	setFrame( frame );
}

void UIWidget::Realign( void ) {
	UIRect2D frame;

	if ( m_flags & WF_STRETCH_VERTICAL ) {
		m_frame.pos.y = 0;
		m_frame.size.height = uii.vidHeight;
	}

	if ( m_flags & WF_STRETCH_HORIZONTAL ) {
		m_frame.pos.x = 0;
		m_frame.size.width = uii.vidWidth;
	}

	if ( m_align & WA_CENTERX ) {
		m_frame.pos.x = uii.vidWidth * 0.5 - m_frame.size.width * 0.5;
	}

	if ( m_align & WA_RIGHT ) {
		m_frame.pos.x = uii.vidWidth - m_frame.size.width;
	} else if ( m_align & WA_LEFT ) {
		m_frame.pos.x = 0;
	}

	if ( m_align & WA_CENTERY ) {
		m_frame.pos.y = uii.vidHeight * 0.5 - m_frame.size.height * 0.5;
	}

	if ( m_align & WA_BOTTOM ) {
		m_frame.pos.y = uii.vidHeight - m_frame.size.height;
	} else if ( m_align & WA_TOP ) {
		m_frame.pos.y = 0;
	}

	if ( ( m_align & ( WA_LEFT | WA_RIGHT | WA_TOP | WA_BOTTOM | WA_CENTERX | WA_CENTERY ) ) || ( m_flags & ( WF_STRETCH_VERTICAL | WF_STRETCH_HORIZONTAL ) ) ) {
		frame = m_frame;
		setFrame( frame );
		m_startingPos = m_frame.pos;
	}
}

void UIWidget::ResetMotion( int type ) {
	AlignPosition();
	m_direction = m_startDirection;
	m_motionType = type;
	if ( type == MOTION_IN ) {
		if ( m_direction == D_FROM_BOTTOM ) {
			setFrame( UIRect2D( UIPoint2D( m_frame.pos.x, 480.0 ), m_frame.size ) );
		} else if ( m_direction == D_FROM_TOP ) {
			setFrame( UIRect2D( UIPoint2D( m_frame.pos.x, -m_frame.size.height - m_parent->m_screenOrigin.y ), m_frame.size ) );
		} else if ( m_direction == D_FROM_LEFT ) {
			setFrame( UIRect2D( UIPoint2D( -m_frame.size.width - m_parent->m_screenOrigin.x, m_frame.pos.y ), m_frame.size ) );
		} else if ( m_direction == D_FROM_RIGHT ) {
			setFrame( UIRect2D( UIPoint2D( 640.0, m_frame.pos.y ), m_frame.size ) );
		} else {
			setFrame( m_frame );
			FrameInitialized();
		}
	}

	m_motionStartTime = uii.realtime / 1000.0 + m_motionDelay;
}

void UIWidget::Motion( void ) {
	float time;
	float frac;
	float edge;
	float step;
	int   i;
	int   num;

	time = uii.realtime / 1000.0;
	if ( m_motionStartTime > time ) {
		return;
	}

	if ( m_fadeInTime != 0 ) {
		m_alpha = ( time - m_motionStartTime ) / m_fadeInTime;
		if ( m_alpha > 1.0 ) {
			m_alpha = 1.0;
		}

		if ( m_motionType == MOTION_OUT ) {
			m_alpha = 1.0 - m_alpha;
		}

		if ( m_inverseAlpha ) {
			m_alpha = 1.0 - m_alpha;
		}
	}

	if ( !m_direction ) {
		return;
	}

	frac = ( time - m_motionStartTime ) / m_motionTime;
	if ( m_motionType == MOTION_OUT ) {
		frac = 1.0 - frac;
		if ( frac <= 0.0 ) {
			if ( m_direction == D_FROM_BOTTOM ) {
				setFrame( UIRect2D( UIPoint2D( m_frame.pos.x, 480.0 ), m_frame.size ) );
			} else if ( m_direction == D_FROM_TOP ) {
				setFrame( UIRect2D( UIPoint2D( m_frame.pos.x, -m_frame.size.height - m_parent->m_screenOrigin.y ), m_frame.size ) );
			} else if ( m_direction == D_FROM_LEFT ) {
				setFrame( UIRect2D( UIPoint2D( -m_frame.size.width - m_parent->m_screenOrigin.x, m_frame.pos.y ), m_frame.size ) );
			} else if ( m_direction == D_FROM_RIGHT ) {
				setFrame( UIRect2D( UIPoint2D( 640.0, m_frame.pos.y ), m_frame.size ) );
			} else if ( m_direction == D_FROM_POINT ) {
				setFrame( UIRect2D( UIPoint2D( m_motionOrigin.x, m_motionOrigin.y ), m_frame.size ) );
			} else {
				setFrame( m_frame );
			}

			m_direction = D_NONE;
			if ( m_resetMotion ) {
				ResetMotion( MOTION_IN );
				m_resetMotion = false;
			}
		}
	} else if ( frac >= 1.0 ) {
		setFrame( UIRect2D( m_startingPos, m_frame.size ) );
		FrameInitialized();
		num = m_children.NumObjects();
		for ( i = 1; i <= num; i++ ) {
			m_children.ObjectAt( i )->FrameInitialized();
		}

		m_direction = D_NONE;
		if ( m_resetMotion ) {
			ResetMotion( MOTION_OUT );
			m_resetMotion = false;
		}
	}

	switch ( m_direction ) {
	case D_FROM_BOTTOM:
		step = frac * ( 480.0 - m_startingPos.y );
		setFrame( UIRect2D( UIPoint2D( m_frame.pos.x, 480.0 - step ), m_frame.size ) );
		break;
	case D_FROM_TOP:
		edge = 0;
		if ( m_parent ) {
			edge = m_parent->m_screenOrigin.y + m_frame.size.height;
		}

		step = frac * ( m_startingPos.y + edge );
		setFrame( UIRect2D( UIPoint2D( m_frame.pos.x, step - edge ), m_frame.size ) );
		break;
	case D_FROM_LEFT:
		edge = 0;
		if ( m_parent ) {
			edge = m_parent->m_screenOrigin.x + m_frame.size.width;
		}

		step = frac * ( m_startingPos.x + edge );
		setFrame( UIRect2D( UIPoint2D( step - edge, m_frame.pos.y ), m_frame.size ) );
		break;
	case D_FROM_RIGHT:
		step = frac * ( 640.0 - m_startingPos.x );
		setFrame( UIRect2D( UIPoint2D( 640.0 - step, m_frame.pos.y ), m_frame.size ) );
		break;
	case D_FROM_POINT:
		setFrame( UIRect2D( UIPoint2D( m_startingPos.x * frac + m_motionOrigin.x * ( 1.0 - frac ), frac * m_startingPos.y + ( 1.0 - frac ) * m_motionOrigin.y ), m_frame.size ) );
		break;
	default:
		break;
	}

	if ( !m_direction ) {
		if ( m_stopSound.length() ) {
			uii.StartLocalSound( m_stopSound.c_str() );
		}
	}
}

UIWidget *UIWidget::getNextSibling( void ) {
	if ( m_parent ) {
		return m_parent->getNextChild( this );
	}

	return NULL;
}

void UIWidget::setShow( bool visible ) {
	m_visible = visible;
	if ( !visible ) {
		if ( IsThisOrChildActive() ) {
			uWinMan.DeactivateCurrentSmart();
		}
	}
}

void UIWidget::Display( const UIRect2D &drawframe, float parent_alpha ) {
	float             color[4];
	float             fade;
	UIKeyCmd         *cmd;
	UIReggedMaterial *material;
	int               i;
	int               num;

	color[0] = 1;
	color[1] = 1;
	color[2] = 1;
	color[3] = 1;
	if ( m_visible ) {
		if ( m_parent ) {
			m_nonScaled = getNoRescale();
		} else {
			m_nonScaled = true;
		}

		if ( m_font ) {
			m_font->m_nonScaled = m_nonScaled;
		}

		for ( i = 1; i <= m_waitCommands.NumObjects(); i++ ) {
			cmd = m_waitCommands.ObjectAt( i );
			if ( cmd->m_executeTime != -1 && uii.GetRealTime() >= cmd->m_executeTime ) {
				uii.Cbuf_AddText( cmd->m_command.c_str() );
				cmd->m_executeTime = -1;
			}
		}

		if ( m_mouseOver && !m_mouseEntered ) {
			if ( m_mouseEnterCmd.length() ) {
				uii.Cbuf_AddText( m_mouseEnterCmd.c_str() );
			}

			m_mouseEntered = 1;
		}

		if ( !m_mouseOver && m_mouseEntered ) {
			if ( m_mouseExitCmd.length() ) {
				uii.Cbuf_AddText( m_mouseExitCmd.c_str() );
			}

			m_mouseEntered = 0;
		}

		if ( m_direction || m_fadeInTime != 0 ) {
			Motion();
		}

		m_screenAlpha = m_alpha * parent_alpha;
		if ( !m_neverDraw ) {
			set2D();
			color[3] = m_screenAlpha;
			uii.SetColor( color );
			if ( m_backgroundColor.a * m_screenAlpha != 0 ) {
				DrawBox( 0, 0, m_frame.size.width, m_frame.size.height, m_backgroundColor, m_backgroundColor.a * m_screenAlpha );
			}

			if ( m_borderstyle == BORDER_OUTLINE ) {
				UIRect2D rect( 0, 0, m_frame.size.width, m_frame.size.height );

				DrawBoxWithSolidBorder( rect, UWhite, m_border_color.m_original, 2, BOXSTYLE_BORDER, m_screenAlpha );
			} else if ( m_borderstyle ) {
				Draw3DBox( 0, 0, m_frame.size.width, m_frame.size.height, m_borderstyle == BORDER_INDENT, m_border_color, m_screenAlpha );
			}

			if ( m_material ) {
				float tint[4];

				tint[0] = 1;
				tint[1] = 1;
				tint[2] = 1;
				tint[3] = m_foregroundColor.a * m_screenAlpha;
				uii.SetColor( tint );
				if ( m_flags & WF_TILESHADER ) {
					DrawPicTiled( 0, 0, m_frame.size.width, m_frame.size.height, m_material->hMat );
				} else {
					DrawPicStretched( 0, 0, m_frame.size.width, m_frame.size.height, 0, 0, 1, 1, m_material->hMat );
				}
			}

			if ( m_staticShaderIndex != -1 ) {
				material = uii.GetStaticMap( m_staticShaderIndex, m_staticShaderName.c_str() );
				if ( material ) {
					DrawPicStretched( 0, 0, m_frame.size.width, m_frame.size.height, 0, 0, 1, 1, material->hMat );
				}
			}

			if ( m_hoverMaterial && m_mouseOver ) {
				DrawPicStretched( 0, 0, m_frame.size.width, m_frame.size.height, 0, 0, 1, 1, m_hoverMaterial->hMat );
			}

			Draw();
			num = m_children.NumObjects();
			for ( i = 1; i <= num; i++ ) {
				m_children.ObjectAt( i )->Display( m_frame, m_screenAlpha );
			}

			if ( m_fadeOverlay != 0 ) {
				fade = uii.realtime / 1000.0;
				fade = ( fade - m_motionStartTime ) / m_fadeOverlay;
				if ( fade > 1.0 ) {
					fade = 1.0;
				}

				if ( m_motionType == MOTION_IN ) {
					fade = 1.0 - fade;
					if ( fade > 0 ) {
						DrawBox( 0, 0, m_frame.size.width, m_frame.size.height, m_backgroundColor, fade );
					}
				}
			}
		}
	}
}

void UIWidget::LinkWaitCommand( str command, int time ) {
	UIKeyCmd *cmd;

	cmd = new UIKeyCmd;
	cmd->m_command = command;
	cmd->m_command.append( " \n" );
	cmd->m_delay = time;
	m_waitCommands.AddObject( cmd );
}

void UIWidget::ActivateOrder( void ) {
	UIWidget *widget;

	for ( widget = this; widget != NULL; widget = widget->getParent() ) {
		if ( widget->getParent() == &uWinMan ) {
			break;
		}
	}

	if ( widget != NULL ) {
		if ( widget->isSubclassOf( UIWidgetContainer ) ) {
			( (UIWidgetContainer *)widget )->SetActiveWidgetOrderNum( this );
		}
	}
}

void UIWidgetContainer::SetLastActiveWidgetOrderNum( void ) {
	if ( !m_currentOrderNumber ) {
		m_currentOrderNumber = 1;
	}

	SetActiveWidgetOrderNum( m_currentOrderNumber );
}

void UIWidgetContainer::setShow( bool visible ) {
	UIWidget::setShow( visible );
	m_visible = visible;
}

void UIWidget::SplitWidgets( Container<UIWidget *> *list, Container<UIWidget *> *bottom, Container<UIWidget *> *middle, Container<UIWidget *> *top ) {
	int       i;
	UIWidget *widget;

	bottom->FreeObjectList();
	middle->FreeObjectList();
	top->FreeObjectList();
	for ( i = 1; i <= list->NumObjects(); i++ ) {
		widget = list->ObjectAt( i );
		if ( widget->m_flags & WF_ALWAYS_BOTTOM ) {
			bottom->AddObject( widget );
		} else if ( widget->m_flags & WF_ALWAYS_TOP ) {
			top->AddObject( widget );
		} else {
			middle->AddObject( widget );
		}
	}
}

void UIWidget::CombineWidgets( Container<UIWidget *> *list, Container<UIWidget *> *bottom, Container<UIWidget *> *middle, Container<UIWidget *> *top ) {
	Container<UIWidget *> *lists[3];
	int                    i;
	int                    j;

	list->ClearObjectList();
	lists[0] = bottom;
	lists[1] = middle;
	lists[2] = top;
	for ( i = 0; i < 3; i++ ) {
		for ( j = 1; j <= lists[i]->NumObjects(); j++ ) {
			list->AddObject( lists[i]->ObjectAt( j ) );
		}
	}
}

void UIWidget::ArrangeWidgetList( Container<UIWidget *> *list ) {
	Container<UIWidget *> bottom;
	Container<UIWidget *> middle;
	Container<UIWidget *> top;

	SplitWidgets( list, &bottom, &middle, &top );
	CombineWidgets( list, &bottom, &middle, &top );
}

void UIWidget::ShowCommand( Event *ev ) {
	str *command;
	int  i;

	command = new str;
	for ( i = 1; i <= ev->NumArgs(); i++ ) {
		command->append( ev->GetToken( i ) );
	}

	m_showCommands.AddObject( command );
}

void UIWidget::KeyCommand( Event *ev ) {
	UIKeyCmd *command;
	int       i;

	command = new UIKeyCmd;
	command->m_key = *ev->GetString( 1 );
	for ( i = 2; i <= ev->NumArgs(); i++ ) {
		command->m_command.append( ev->GetToken( i ) );
	}

	m_keyCommands.AddObject( command );
}

void UIWidget::HideCommand( Event *ev ) {
	str *command;
	int  i;

	command = new str;
	for ( i = 1; i <= ev->NumArgs(); i++ ) {
		command->append( ev->GetToken( i ) );
	}

	m_hideCommands.AddObject( command );
}

void UIWidget::ActivateGroup( Event *ev ) {
	str       group = ev->GetString( 1 );
	UIWidget *widget;

	uii.DPrintf( "UIWidget::ActivateGroup( %s )\n", group.c_str() );

	for ( widget = getLastSibling(); widget; widget = getPrevSibling( widget ) ) {
		if ( widget->m_groupId == group ) {
			break;
		}
	}

	if ( !widget ) {
		uii.DPrintf( "UIWidget::ActivateGroup() : Invalid group specified.\n" );
		return;
	}

	active_group = group;

	for ( widget = getLastSibling(); widget; widget = getPrevSibling( widget ) ) {
		if ( widget->m_groupId.length() ) {
			if ( widget->m_groupId == group ) {
				widget->ResetMotion( MOTION_IN );
				widget->Enable();
			} else {
				widget->ResetMotion( MOTION_OUT );
				widget->Disable();
			}
		}
	}

	if ( m_groupId.length() ) {
		if ( m_groupId == group ) {
			Enable();
		} else {
			Disable();
		}
	}

	uWinMan.ActivateFirstInContainer();
}

void UIWidget::EnableGroup( Event *ev ) {
	str       group = ev->GetString( 1 );
	UIWidget *widget;

	for ( widget = getLastSibling(); widget; widget = getPrevSibling( widget ) ) {
		if ( widget->m_groupId.length() && ( widget->m_groupId == group ) ) {
			widget->ResetMotion( MOTION_IN );
			widget->Enable();
		}
	}

	if ( m_groupId.length() && ( m_groupId == group ) ) {
		Enable();
	}
}

void UIWidget::DisableGroup( Event *ev ) {
	str       group = ev->GetString( 1 );
	UIWidget *widget;

	for ( widget = getLastSibling(); widget; widget = getPrevSibling( widget ) ) {
		if ( widget->m_groupId.length() && ( widget->m_groupId == group ) ) {
			widget->ResetMotion( MOTION_OUT );
			widget->Disable();
		}
	}

	if ( m_groupId.length() && ( m_groupId == group ) ) {
		Disable();
	}
}

void UIWidget::LayoutWaitCommand( Event *ev ) {
	LinkWaitCommand( ev->GetString( 1 ), ev->GetInteger( 2 ) );
}

void UIWidget::LayoutResetMotion( Event *ev ) {
	if ( ev->NumArgs() >= 1 ) {
		str type = ev->GetString( 1 );

		if ( type == "in" ) {
			ResetMotion( MOTION_IN );
		} else if ( type == "out" ) {
			ResetMotion( MOTION_OUT );
		} else if ( type == "inout" ) {
			ResetMotion( MOTION_IN );
			m_resetMotion = true;
		} else if ( type == "outin" ) {
			ResetMotion( MOTION_OUT );
			m_resetMotion = true;
		} else if ( type == "none" ) {
			m_motionTime = 0;
		}
	}
}
