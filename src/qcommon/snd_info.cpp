extern "C" {
#include "snd_local.h"
}
#include "tiki_script.h"

extern "C" void load_sfx_info( void ) {
	TikiScript  script;
	char        buffer[256];
	float       defaultmindist;
	float       defaultvolume;
	float       value;
	const char *token;
	const char *src;
	int         i;

	defaultmindist = 160.0f;
	defaultvolume = 1.0f;

	sfx_infos[0].name[0] = 0;
	sfx_infos[0].mindist = defaultmindist;
	sfx_infos[0].volume = defaultvolume;
	sfx_infos[0].loopstart = -1;
	sfx_infos[0].loopend = -1;
	sfx_infos[0].maxnumber = 5;
	sfx_infos[0].maxfactor = -1.0f;
	sfx_infos[0].localsound = 0;
	number_of_sfx_infos = 1;

	for ( i = 0; i < 10; i++ ) {
		sprintf( buffer, "global/sound%d.txt", i );
		if ( !script.LoadFile( buffer, qtrue ) ) {
			continue;
		}

		Com_Printf( "Loading %s\n", buffer );
		while ( script.TokenAvailable( qtrue ) ) {
			token = script.GetToken( qtrue );
			if ( !Q_stricmp( token, "sound" ) ) {
				if ( script.TokenAvailable( qtrue ) ) {
					src = script.GetToken( qtrue );
					if ( number_of_sfx_infos == MAX_SFX_INFOS ) {
						Com_DPrintf( "Too many sound infos specified\n" );
						break;
					}

					number_of_sfx_infos++;
					strcpy( sfx_infos[number_of_sfx_infos - 1].name, src );

					sfx_infos[number_of_sfx_infos - 1].mindist = defaultmindist;
					sfx_infos[number_of_sfx_infos - 1].volume = defaultvolume;
					sfx_infos[number_of_sfx_infos - 1].loopstart = -1;
					sfx_infos[number_of_sfx_infos - 1].loopend = -1;
					sfx_infos[number_of_sfx_infos - 1].maxnumber = 5;
					sfx_infos[number_of_sfx_infos - 1].maxfactor = -1.0f;
					sfx_infos[number_of_sfx_infos - 1].localsound = 0;
				}
			} else if ( !Q_stricmp( token, "mindist" ) ) {
				if ( script.TokenAvailable( qtrue ) ) {
					value = atof( script.GetToken( qtrue ) );
					sfx_infos[number_of_sfx_infos - 1].mindist = value;
					if ( value < 0.0f ) {
						sfx_infos[number_of_sfx_infos - 1].mindist = defaultmindist;
						Com_DPrintf( "Minimum distance (%f) out of range for sound %s\n", value, sfx_infos[number_of_sfx_infos - 1].name );
					}
				}
			} else if ( !Q_stricmp( token, "maxdist" ) ) {
				if ( script.TokenAvailable( qtrue ) ) {
					script.GetToken( qtrue );
				}
			} else if ( !Q_stricmp( token, "volume" ) ) {
				if ( script.TokenAvailable( qtrue ) ) {
					value = atof( script.GetToken( qtrue ) );
					sfx_infos[number_of_sfx_infos - 1].volume = value;
					if ( value < 0.0f || value > 1.0f ) {
						sfx_infos[number_of_sfx_infos - 1].volume = defaultvolume;
						Com_DPrintf( "Volume (%f) out of range for sound %s\n", value, sfx_infos[number_of_sfx_infos - 1].name );
					}
				}
			} else if ( !Q_stricmp( token, "loopstart" ) ) {
				if ( script.TokenAvailable( qtrue ) ) {
					sfx_infos[number_of_sfx_infos - 1].loopstart = atoi( script.GetToken( qtrue ) );
				}
			} else if ( !Q_stricmp( token, "loopend" ) ) {
				if ( script.TokenAvailable( qtrue ) ) {
					sfx_infos[number_of_sfx_infos - 1].loopend = atoi( script.GetToken( qtrue ) );
				}
			} else if ( !Q_stricmp( token, "maxnumber" ) ) {
				if ( script.TokenAvailable( qtrue ) ) {
					sfx_infos[number_of_sfx_infos - 1].maxnumber = atoi( script.GetToken( qtrue ) );
				}
			} else if ( !Q_stricmp( token, "maxfactor" ) ) {
				if ( script.TokenAvailable( qtrue ) ) {
					value = atof( script.GetToken( qtrue ) );
					sfx_infos[number_of_sfx_infos - 1].maxfactor = value;
				}
			} else if ( !Q_stricmp( token, "localsound" ) ) {
				sfx_infos[number_of_sfx_infos - 1].localsound = 1;
			} else if ( !Q_stricmp( token, "defaultmindist" ) ) {
				if ( script.TokenAvailable( qtrue ) ) {
					value = atof( script.GetToken( qtrue ) );
					defaultmindist = value;
					if ( value < 0.0f ) {
						defaultmindist = 160.0f;
						Com_DPrintf( "Default minimum distance (%f) out of range\n", value );
					}
				}
			} else if ( !Q_stricmp( token, "defaultmaxdist" ) ) {
				if ( script.TokenAvailable( qtrue ) ) {
					script.GetToken( qtrue );
				}
			} else if ( !Q_stricmp( token, "defaultvolume" ) ) {
				if ( script.TokenAvailable( qtrue ) ) {
					value = atof( script.GetToken( qtrue ) );
					defaultvolume = value;
					if ( value < 0.0f || value > 1.0f ) {
						defaultvolume = 1.0f;
						Com_DPrintf( "Default volume (%f) out of range\n", value );
					}
				}
			}
		}
	}

	script.Close();
	sfx_infos[0].mindist = defaultmindist;
	sfx_infos[0].name[0] = 0;
	sfx_infos[0].volume = defaultvolume;
}
