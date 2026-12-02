#include "cl_ui.h"
#include "ulist.h"
#include "cl_uiview3d.h"
#include "uiwindowmanager.h"
#include "bg_public.h"

extern "C" {
#include "client.h"
}

View3D::View3D() {
	m_noRescale = true;
	setBackgroundColor( UClear, true );
	setBorderStyle( BORDER_NONE );
	AllowActivate( true );
	m_printfadetime = 0;
	m_print_mat = NULL;
	m_locationprint = 0;
	m_print_width = -1;
	m_print_height = -1;
}

void View3D::UpdateCenterPrint( const char *s, float alpha ) {
	m_printstring = s;
	if ( *s == '@' ) {
		m_print_mat = uWinMan.RegisterShader( s + 1 );
	} else {
		m_print_mat = NULL;
	}

	m_printalpha = alpha;
	m_locationprint = 0;
	m_printfadetime = 4000;
}

void View3D::UpdateLocationPrint( int x, int y, const char *s, float alpha, int width, int height ) {
	m_printstring = s;
	if ( *s == '@' ) {
		m_print_mat = uWinMan.RegisterShader( s + 1 );
	} else {
		m_print_mat = NULL;
	}

	m_printalpha = alpha;
	m_printfadetime = 4000;
	m_x_coord = x;
	m_y_coord = y;
	m_print_width = width;
	m_print_height = height;
	m_locationprint = 1;
}

void View3D::ClearPrint( void ) {
	m_printfadetime = 0;
}

void View3D::DrawFades( void ) {
	clSnapshot_t *snap;
	clSnapshot_t *old;

	snap = &cl.snap;
	while ( snap->serverTime > cl.serverTime ) {
		old = &cl.snapshots[( snap->messageNum - 1 ) & PACKET_MASK];
		if ( !old->valid || old->messageNum != snap->messageNum - 1 || old->serverTime >= snap->serverTime ) {
			break;
		}
		snap = old;
	}

	re.SetFull2DWindow( qtrue );
	if ( cls.state == CA_ACTIVE && snap->ps.blend[3] > 0 ) {
		re.SetColor( snap->ps.blend );
		switch ( snap->ps.stats[STAT_ADDFADE] ) {
		case 0:
			re.DrawBox( 0, 0, m_screenFrame.size.width, m_screenFrame.size.height );
			break;
		case 1:
			re.AddBox( 0, 0, m_screenFrame.size.width, m_screenFrame.size.height );
			break;
		case 2:
			m_fade_mat = uWinMan.RegisterShader( "textures/special/drugfade" );
			re.DrawStretchPic( 0, 0, m_screenFrame.size.width, m_screenFrame.size.height, 0, 0, 1, 1, m_fade_mat->hMat );
			break;
		case 3:
			m_fade_mat = uWinMan.RegisterShader( "textures/special/icefade" );
			re.DrawStretchPic( 0, 0, m_screenFrame.size.width, m_screenFrame.size.height, 0, 0, 1, 1, m_fade_mat->hMat );
			break;
		}
	}

	set2D();
}

void View3D::OnActivate( Event *ev ) {
	UIWidget *widget;

	UI_CloseInventory();
	cls.keyCatchers &= ~KEYCATCH_UI;

	UList<UIWidget *> list;
	for ( widget = m_parent->getFirstChild(); widget != NULL; widget = m_parent->getNextChild( widget ) ) {
		if ( widget->isAlwaysOnBottom() && widget != this ) {
			list.AddTail( widget );
		}
	}

	list.IterateFromHead();
	while ( list.IsCurrentValid() ) {
		list.getCurrent()->BringToFrontPropogated();
		list.IterateNext();
	}
}

void View3D::Draw2D( void ) {
	if ( !cls.takingScreenshot ) {
		DrawFades();
	}

	DrawLetterbox();
	if ( fps->integer && !cls.takingScreenshot ) {
		DrawFPS();
	}

	if ( cl_debuggraph->integer || cl_timegraph->integer ) {
		if ( cls.takingScreenshot ) {
			return;
		}

		SCR_DrawDebugGraph();
	}

	if ( !cls.takingScreenshot ) {
		if ( cge ) {
			cge->CG_Draw2D();
		}

		if ( m_locationprint ) {
			LocationPrint();
		} else {
			CenterPrint();
		}
	}
}

void View3D::Draw( void ) {
	if ( cls.state != CA_DISCONNECTED ) {
		SCR_DrawScreenField();
	}

	set2D();
	re.SavePerformanceCounters();
	Draw2D();
}

void View3D::Pressed( Event *ev ) {
	IN_MouseOff();
	OnActivate( NULL );
}

void UI_DrawPillarboxes( void ) {
	float             xscale;
	float             yscale;
	float             x;
	float             w;
	UIReggedMaterial *mat;

	if ( cls.glconfig.wideScreen ) {
		xscale = UI_GetWidthScale();
		yscale = UI_GetHeightScale();
		x = UI_GetWidthOffset();
		re.SetColor( colorWhite );
		mat = uWinMan.RegisterShader( "border1_left.tga" );
		if ( mat ) {
			w = yscale * 480.0 * re.GetShaderWidth( mat->hMat ) / re.GetShaderHeight( mat->hMat );
			re.SetFull2DWindow( qtrue );
			re.DrawStretchPic( x - w, 0.0 * yscale, w, yscale * 480.0, 0, 0, 1, 1, mat->hMat );
			re.DrawStretchPic( x + xscale * 640.0, 0.0 * yscale, w, yscale * 480.0, 1, 0, 0, 1, mat->hMat );
			re.SetFull2DWindow( qfalse );
		}
	}
}

CLASS_DECLARATION( UIWidget, View3D, NULL ) {
	{ &W_Activated, &View3D::OnActivate },
	{ &W_Deactivated, &View3D::OnDeactivate },
	{ &W_LeftMouseDown, &View3D::Pressed },
	{ NULL, NULL }
};
void View3D::FrameInitialized( void ) {
	Connect( this, W_Activated, W_Activated );
	Connect( this, W_Deactivated, W_Deactivated );
}

void View3D::OnDeactivate( Event *ev ) {
	cls.keyCatchers |= KEYCATCH_UI;
}

void View3D::DrawFPS( void ) {
	char    str[128];
	UIFont *font;
	float   y;

	sprintf( str, "FPS %4.1f", currentfps );
	if ( currentfps > 23.94f ) {
		m_font->setColor( UWhite );
	} else if ( currentfps > TARGET_FRAMERATE ) {
		m_font->setColor( UYellow );
	} else {
		m_font->setColor( URed );
	}

	y = m_frame.pos.y + m_frame.size.height;
	m_font->Print( m_font->getHeight(), y - m_font->getHeight() * 3.0, str, -1, 0, 0, 0, 1, 1 );
	font = m_font;
	font->setColor( UWhite );
	sprintf( str, "wt%5d wv%5d cl%d", cl_perfWorldTris, cl_perfWorldVerts, cl_perfSphereLights );
	y = m_frame.pos.y + m_frame.size.height;
	m_font->Print( m_font->getHeight(), y - m_font->getHeight() * 2.0, str, -1, 0, 0, 0, 1, 1 );
	sprintf( str, "t%5d v%5d Mtex%5.2f", cl_perfTris, cl_perfVerts, cl_perfTextureBytes / 1000000.0 );
	y = m_frame.pos.y + m_frame.size.height;
	m_font->Print( m_font->getHeight(), y - m_font->getHeight(), str, -1, 0, 0, 0, 1, 1 );
	font = m_font;
	font->setColor( UBlack );
}

void View3D::CenterPrint( void ) {
	float alpha;
	float w;
	float h;

	if ( m_printfadetime == 0 ) {
		return;
	}

	if ( m_printfadetime > 3250.0 ) {
		alpha = 1.0 - ( m_printfadetime - 3250.0 ) / 750.0 * m_printalpha;
	} else if ( m_printfadetime < 750.0 ) {
		alpha = ( m_printfadetime / 750.0 ) * m_printalpha;
	} else {
		alpha = 1.0;
	}

	if ( alpha > 1.0 ) {
		alpha = 1.0;
	} else if ( alpha < 0 ) {
		alpha = 0;
	}

	if ( m_print_mat ) {
		if ( m_print_mat->hMat ) {
			float color[4];

			color[0] = alpha;
			color[1] = alpha;
			color[2] = alpha;
			color[3] = alpha;
			re.SetColor( color );
			w = re.GetShaderWidth( m_print_mat->hMat ) * UI_GetWidthScale();
			h = re.GetShaderHeight( m_print_mat->hMat ) * UI_GetHeightScale();
			re.DrawStretchPic( ( m_frame.getMaxX() - w ) * 0.5, ( m_frame.getMaxY() - h ) * 0.5, w, h, 0, 0, 1, 1, m_print_mat->hMat );
		}
	} else {
		m_font->setColor( UColor( 0, 0, 0, alpha ) );
		m_font->PrintJustified( getClientFrame() + UIPoint2D( UI_GetWidthScale(), UI_GetHeightScale() ), JUSTIFY_CENTER, JUSTIFY_VCENTER, m_printstring.c_str(), 0, 0, 0, UI_GetWidthScale(), UI_GetHeightScale() );
		m_font->setColor( UColor( 1, 1, 1, alpha ) );
		m_font->PrintJustified( getClientFrame(), JUSTIFY_CENTER, JUSTIFY_VCENTER, m_printstring.c_str(), 0, 0, 0, UI_GetWidthScale(), UI_GetHeightScale() );
		m_font->setColor( UBlack );
	}

	m_printfadetime -= cls.frametime;
	if ( m_printfadetime < 0 ) {
		m_printfadetime = 0;
	}
}

void View3D::LocationPrint( void ) {
	float alpha;
	int   x;
	int   y;
	int   horz;
	int   vert;

	horz = JUSTIFY_LEFT;
	vert = JUSTIFY_TOP;

	if ( m_printfadetime != 0 ) {
		if ( m_printfadetime > 3250.0 ) {
			alpha = 1.0 - ( m_printfadetime - 3250.0 ) / 750.0 * m_printalpha;
		} else if ( m_printfadetime < 750.0 ) {
			alpha = ( m_printfadetime / 750.0 ) * m_printalpha;
		} else {
			alpha = 1.0;
		}

		if ( alpha > 1.0 ) {
			alpha = 1.0;
		} else if ( alpha < 0 ) {
			alpha = 0;
		}

		x = (int)( m_x_coord * UI_GetWidthScale() + UI_GetWidthOffset() );
		y = (int)( ( 480 - m_y_coord - m_font->getHeight() ) / 480.0 * m_screenFrame.size.height );
		if ( m_x_coord == -1 ) {
			horz = JUSTIFY_CENTER;
			x = 0;
		}

		if ( m_y_coord == -1 ) {
			vert = JUSTIFY_VCENTER;
			y = 0;
		}

		if ( m_print_mat ) {
			if ( m_print_mat->hMat ) {
				float color[4];
				float w;
				float h;
				float px;
				float py;

				color[0] = alpha;
				color[1] = alpha;
				color[2] = alpha;
				color[3] = alpha;
				re.SetColor( color );
				w = UI_GetWidthScale() * m_print_width;
				h = UI_GetHeightScale() * m_print_height;
				px = UI_GetWidthScale() * m_x_coord + UI_GetWidthOffset();
				py = UI_GetHeightScale() * m_y_coord;
				if ( m_printstring == "@ui/quicksavecam/quicksavecam" ) {
					px = UI_GetWidthScale() * m_x_coord;
					if ( cls.glconfig.wideScreen && Cvar_VariableIntegerValue( "ui_consolehud" ) ) {
						px = cls.glconfig.vidWidth / 6.0;
						py = cls.glconfig.vidHeight / 14.25;
					}
				}
				re.DrawStretchPic( px, py, w, h, 0, 0, 1, 1, m_print_mat->hMat );
			}
		} else {
			m_font->setColor( UColor( 0, 0, 0, alpha ) );
			m_font->PrintJustified( getClientFrame() + UIPoint2D( x + UI_GetWidthScale(), y + UI_GetHeightScale() ), horz, vert, m_printstring.c_str(), 0, 0, 0, UI_GetWidthScale(), UI_GetHeightScale() );
			m_font->setColor( UColor( 1, 1, 1, alpha ) );
			m_font->PrintJustified( getClientFrame() + UIPoint2D( x, y ), horz, vert, m_printstring.c_str(), 0, 0, 0, UI_GetWidthScale(), UI_GetHeightScale() );
			m_font->setColor( UBlack );
		}

		m_printfadetime -= cls.frametime;
		if ( m_printfadetime < 0 ) {
			m_printfadetime = 0;
		}
	} else {
		m_locationprint = 0;
	}
}

void View3D::DrawLetterbox( void ) {
	vec4_t col;
	float  frac;

	col[0] = 0;
	col[1] = 0;
	col[2] = 0;
	col[3] = 1;

	frac = cl.snap.ps.stats[STAT_LETTERBOX] / (double)MAX_LETTERBOX_SIZE;
	if ( frac <= 0 || !ui_letterbox->integer || cls.state != CA_ACTIVE ) {
		m_letterboxactive = qfalse;
		return;
	}

	re.SetFull2DWindow( qtrue );
	m_letterboxactive = qtrue;
	re.SetColor( col );
	re.DrawBox( 0, 0, m_screenFrame.size.width, m_screenFrame.size.height * frac );
	re.DrawBox( 0, m_screenFrame.size.height - frac * m_screenFrame.size.height, m_screenFrame.size.width, m_screenFrame.size.height );
	set2D();
}

