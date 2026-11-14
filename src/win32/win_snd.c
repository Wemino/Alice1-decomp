#include <windows.h>

#include "q_shared.h"
#include "client.h"
#include "win_local.h"
#include "cdapfn.h"
#include "snd_local.h"
#include "bg_public.h"

#define MAX_MILES_CHANNELS	32
#define MAX_LOOP_SOUNDS		64
#define MAX_DIALOG_CHANNELS	4

#define _FACDS						0x878
#define MAKE_DSHRESULT( code )		MAKE_HRESULT( 1, _FACDS, code )

#define DSERR_INVALIDPARAM			E_INVALIDARG
#define DSERR_ALLOCATED				MAKE_DSHRESULT( 10 )
#define DSERR_INVALIDCALL			MAKE_DSHRESULT( 50 )
#define DSERR_PRIOLEVELNEEDED		MAKE_DSHRESULT( 70 )
#define DSERR_BUFFERLOST			MAKE_DSHRESULT( 150 )

#define DS_OK						S_OK

#define DSBSTATUS_PLAYING			0x00000001
#define DSBSTATUS_BUFFERLOST		0x00000002

#define DSBPLAY_LOOPING				0x00000001

#define DSBCAPS_LOCHARDWARE			0x00000004
#define DSBCAPS_LOCSOFTWARE			0x00000008
#define DSBCAPS_CTRLFREQUENCY		0x00000020

#define DSSCL_NORMAL				0x00000001

#define SECONDARY_BUFFER_SIZE		0x10000

typedef struct {
	DWORD			dwSize;
	DWORD			dwFlags;
	DWORD			dwBufferBytes;
	DWORD			dwUnlockTransferRate;
	DWORD			dwPlayCpuOverhead;
} DSBCAPS;

typedef struct {
	DWORD			dwSize;
	DWORD			dwFlags;
	DWORD			dwBufferBytes;
	DWORD			dwReserved;
	LPWAVEFORMATEX	lpwfxFormat;
	GUID			guid3DAlgorithm;
} DSBUFFERDESC;

typedef struct IDirectSoundBuffer	IDirectSoundBuffer;

typedef struct {
	void		*QueryInterface;
	void		*AddRef;
	ULONG		( WINAPI *Release )( IDirectSoundBuffer *This );
	HRESULT		( WINAPI *GetCaps )( IDirectSoundBuffer *This, DSBCAPS *pDSBufferCaps );
	HRESULT		( WINAPI *GetCurrentPosition )( IDirectSoundBuffer *This, LPDWORD pdwCurrentPlayCursor, LPDWORD pdwCurrentWriteCursor );
	void		*GetFormat;
	void		*GetVolume;
	void		*GetPan;
	void		*GetFrequency;
	HRESULT		( WINAPI *GetStatus )( IDirectSoundBuffer *This, LPDWORD pdwStatus );
	void		*Initialize;
	HRESULT		( WINAPI *Lock )( IDirectSoundBuffer *This, DWORD dwOffset, DWORD dwBytes, LPVOID *ppvAudioPtr1, LPDWORD pdwAudioBytes1, LPVOID *ppvAudioPtr2, LPDWORD pdwAudioBytes2, DWORD dwFlags );
	HRESULT		( WINAPI *Play )( IDirectSoundBuffer *This, DWORD dwReserved1, DWORD dwPriority, DWORD dwFlags );
	void		*SetCurrentPosition;
	void		*SetFormat;
	void		*SetVolume;
	void		*SetPan;
	void		*SetFrequency;
	HRESULT		( WINAPI *Stop )( IDirectSoundBuffer *This );
	HRESULT		( WINAPI *Unlock )( IDirectSoundBuffer *This, LPVOID pvAudioPtr1, DWORD dwAudioBytes1, LPVOID pvAudioPtr2, DWORD dwAudioBytes2 );
	HRESULT		( WINAPI *Restore )( IDirectSoundBuffer *This );
} IDirectSoundBufferVtbl;

struct IDirectSoundBuffer {
	IDirectSoundBufferVtbl	*lpVtbl;
};

typedef IDirectSoundBuffer	*LPDIRECTSOUNDBUFFER;

typedef struct IDirectSound	IDirectSound;

typedef struct {
	void		*QueryInterface;
	void		*AddRef;
	ULONG		( WINAPI *Release )( IDirectSound *This );
	HRESULT		( WINAPI *CreateSoundBuffer )( IDirectSound *This, DSBUFFERDESC *pcDSBufferDesc, IDirectSoundBuffer **ppDSBuffer, void *pUnkOuter );
	void		*GetCaps;
	void		*DuplicateSoundBuffer;
	HRESULT		( WINAPI *SetCooperativeLevel )( IDirectSound *This, HWND hwnd, DWORD dwLevel );
	void		*Compact;
	void		*GetSpeakerConfig;
	void		*SetSpeakerConfig;
	void		*Initialize;
} IDirectSoundVtbl;

struct IDirectSound {
	IDirectSoundVtbl	*lpVtbl;
};

typedef IDirectSound	*LPDIRECTSOUND;

HRESULT ( WINAPI *pDirectSoundCreate )( GUID FAR *lpGUID, LPDIRECTSOUND FAR *lplpDS, void FAR *pUnkOuter );
#define iDirectSoundCreate( a, b, c )	pDirectSoundCreate( a, b, c )

static qboolean	dsound_init;
static int		sample16;
static DWORD	gSndBufSize;
static DWORD	locksize;
static LPDIRECTSOUND pDS;
static LPDIRECTSOUNDBUFFER pDSBuf, pDSPBuf;
static HINSTANCE hInstDS;

#define PROVIDER_NONE		0
#define PROVIDER_SOFTWARE	1
#define PROVIDER_DOLBY		2
#define PROVIDER_EAX		3
#define PROVIDER_EAX2		4
#define PROVIDER_A3D		5

typedef struct {
	HPROVIDER	handle;
	H3DPOBJECT	listener;
	int			max_samples;
	int			type;
	int			reverb_supported;
} milesProvider_t;

typedef struct {
	H3DSAMPLE			handle;
	int					state;
	sfx_t				*thesfx;
	float				org_x;
	float				org_y;
	float				org_z;
	int					entnum;
	int					entchannel;
	int					fixed_origin;
	float				master_vol;
	float				max_dist;
	float				origin_time;
	int					looping;
	int					loop_block;
	float				trace_time;
	int					end_time;
	int					at_listener;
} milesChannel_t;

typedef struct {
	vec3_t		origin;
	vec3_t		delta;
	vec3_t		velocity;
	sfx_t		*sfx;
	int			playing;
	int			channel;
	int			merged;
	float		volume;
	int			start_time;
	int			active;
	int			stationary;
	float		base_volume;
	float		min_dist;
} milesLoopSound_t;

typedef struct {
	HSAMPLE		handle;
	int			state;
	int			entnum;
	int			entchannel;
	float		volume;
	float		min_dist;
	int			at_listener;
} dialogChannel_t;

HSAMPLE s_mp3Sample;
void *s_mp3Buffer;
int s_mp3Length;
PCMWAVEFORMAT s_milesWaveFormat;
milesProvider_t s_milesProvider;
milesProvider_t s_milesExtraProvider;
int s_reverbEnabled;
milesChannel_t s_milesChannels[ MAX_MILES_CHANNELS ];
float s_roomEffectVolumes[ eax_totalnumber ] = {
	0.5f, 0.25f, 0.417f, 0.653f, 0.208f, 0.5f,
	0.403f, 0.5f, 0.5f, 0.361f, 0.5f, 0.153f,
	0.361f, 0.444f, 0.25f, 0.111f, 0.111f, 0.194f,
	1.0f, 0.097f, 0.208f, 0.652f, 1.0f, 0.875f,
	0.139f, 0.486f
};
int fading;
float s_fadeVolume;
float s_fadeStartTime;
float s_fadeEndTime;
milesLoopSound_t s_milesLoopSounds[ MAX_LOOP_SOUNDS ];
int s_milesSavedVolume = 127;
int s_milesActive = 1;
HDIGDRIVER s_milesDigitalDriver;
dialogChannel_t s_dialogChannels[ MAX_DIALOG_CHANNELS ];
int s_loopWarningTime;
int s_reverbRoomType;
float s_reverbLevel;
int s_reverbApplied;
HINSTANCE s_milesLibrary;
float s_lastMasterVolume;
float s_defaultMinDistance;
float s_defaultMaxDistance;
float s_defaultConeAngle;
int USE_MILES = 1;
music_channel_t s_musicChannels[ 2 ];

cvar_t *s_milesdriver;
cvar_t *s_show_sounds;
cvar_t *s_speaker_type;
cvar_t *s_reverb;
cvar_t *s_show_cpu;
cvar_t *s_show_num_active_sounds;
cvar_t *s_show_sounds_really_playing;

int ( AILCALL *AIL_end_sample )( HSAMPLE handle );
void ( AILCALL *AIL_init_sample )( HSAMPLE handle );
int ( AILCALL *AIL_set_named_sample_file )( HSAMPLE handle, const char *name, void *data, int size, int block );
void ( AILCALL *AIL_set_sample_loop_count )( HSAMPLE handle, int count );
void ( AILCALL *AIL_start_sample )( HSAMPLE handle );
int ( AILCALL *AIL_3D_sample_length )( H3DSAMPLE handle );
int ( AILCALL *AIL_enumerate_3D_providers )( HPROENUM *next, HPROVIDER *provider, char **name );
int ( AILCALL *AIL_open_3D_provider )( HPROVIDER provider );
char *( AILCALL *AIL_last_error )( void );
int ( AILCALL *AIL_set_3D_provider_preference )( HPROVIDER handle, const char *name, float *value );
void ( AILCALL *AIL_set_preference )( int preference, int value );
int ( AILCALL *AIL_waveOutOpen )( HDIGDRIVER *driver, int waveOut, int device, PCMWAVEFORMAT *format );
void ( AILCALL *AIL_waveOutClose )( HDIGDRIVER driver );
void ( AILCALL *AIL_digital_configuration )( HDIGDRIVER driver, int rate, int format, char *name );
int ( AILCALL *AIL_set_3D_sample_effects_level )( H3DSAMPLE handle, float value );
int ( AILCALL *AIL_set_3D_sample_preference )( H3DSAMPLE handle, const char *name, float *value );
int ( AILCALL *AIL_sample_ms_position )( HSAMPLE handle, int *total, int *current );
int ( AILCALL *AIL_set_digital_master_volume )( HDIGDRIVER handle, int value );
int ( AILCALL *AIL_digital_master_volume )( HDIGDRIVER handle );
void ( AILCALL *AIL_resume_3D_sample )( H3DSAMPLE handle );
void ( AILCALL *AIL_resume_sample )( HSAMPLE handle );
int ( AILCALL *AIL_3D_sample_status )( H3DSAMPLE handle );
void ( AILCALL *AIL_stop_3D_sample )( H3DSAMPLE handle );
void ( AILCALL *AIL_stop_sample )( HSAMPLE handle );
int ( AILCALL *AIL_set_3D_room_type )( HPROVIDER handle, int value );
int ( AILCALL *AIL_3D_provider_attribute )( HPROVIDER handle, const char *name, void *value );
HSAMPLE ( AILCALL *AIL_allocate_sample_handle )( HDIGDRIVER driver );
H3DPOBJECT ( AILCALL *AIL_open_3D_listener )( HPROVIDER provider );
H3DSAMPLE ( AILCALL *AIL_allocate_3D_sample_handle )( HPROVIDER provider );
int ( AILCALL *AIL_startup )( void );
void ( AILCALL *AIL_shutdown )( void );
void ( AILCALL *AIL_close_3D_provider )( HPROVIDER provider );
void ( AILCALL *AIL_close_3D_listener )( H3DPOBJECT listener );
void ( AILCALL *AIL_release_3D_sample_handle )( H3DSAMPLE handle );
void ( AILCALL *AIL_end_3D_sample )( H3DSAMPLE handle );
void ( AILCALL *AIL_release_sample_handle )( HSAMPLE handle );
int ( AILCALL *AIL_digital_handle_release )( HDIGDRIVER driver );
int ( AILCALL *AIL_digital_handle_reacquire )( HDIGDRIVER driver );
void ( AILCALL *AIL_set_3D_position )( H3DPOBJECT obj, float x, float y, float z );
void ( AILCALL *AIL_set_3D_velocity_vector )( H3DPOBJECT obj, float x, float y, float z );
void ( AILCALL *AIL_set_3D_sample_distances )( H3DSAMPLE handle, float maxDist, float minDist );
int ( AILCALL *AIL_set_3D_sample_file )( H3DSAMPLE handle, void *data );
void ( AILCALL *AIL_start_3D_sample )( H3DSAMPLE handle );
void ( AILCALL *AIL_set_3D_sample_volume )( H3DSAMPLE handle, int volume );
void ( AILCALL *AIL_set_3D_sample_loop_count )( H3DSAMPLE handle, int count );
void ( AILCALL *AIL_set_3D_sample_offset )( H3DSAMPLE handle, int offset );
void ( AILCALL *AIL_3D_position )( H3DPOBJECT obj, float *x, float *y, float *z );
void ( AILCALL *AIL_set_3D_orientation )( H3DPOBJECT obj, float fx, float fy, float fz, float ux, float uy, float uz );
int ( AILCALL *AIL_digital_CPU_percent )( HDIGDRIVER driver );
void ( AILCALL *AIL_set_3D_sample_loop_block )( H3DSAMPLE handle, int start, int end );
void ( AILCALL *AIL_set_sample_ms_position )( HSAMPLE handle, int ms );
void ( AILCALL *AIL_set_sample_volume )( HSAMPLE handle, int volume );
int ( AILCALL *AIL_active_sample_count )( HDIGDRIVER driver );
void ( AILCALL *AIL_set_3D_speaker_type )( HPROVIDER provider, int type );
void ( AILCALL *AIL_set_3D_sample_occlusion )( H3DSAMPLE handle, float value );
void ( AILCALL *AIL_set_3D_sample_obstruction )( H3DSAMPLE handle, float value );
void ( AILCALL *AIL_3D_sample_attribute )( H3DSAMPLE handle, const char *name, void *value );
void ( AILCALL *AIL_set_sample_loop_block )( HSAMPLE handle, int start, int end );
void ( AILCALL *AIL_set_sample_position )( HSAMPLE handle, int pos );
int ( AILCALL *AIL_sample_granularity )( HSAMPLE handle );
int ( AILCALL *AIL_sample_playback_rate )( HSAMPLE handle );
void ( AILCALL *AIL_set_sample_pan )( HSAMPLE handle, int pan );
int ( AILCALL *AIL_sample_status )( HSAMPLE handle );


static const char *DSoundError( int error ) {
	switch ( error ) {
	case DSERR_BUFFERLOST:
		return "DSERR_BUFFERLOST";
	case DSERR_INVALIDCALL:
		return "DSERR_INVALIDCALLS";
	case DSERR_INVALIDPARAM:
		return "DSERR_INVALIDPARAM";
	case DSERR_PRIOLEVELNEEDED:
		return "DSERR_PRIOLEVELNEEDED";
	}

	return "unknown";
}

qboolean S_NeedFullRestart( void ) {
	cvar_t	*cv;

	cv = Cvar_Get( "s_initsound", "1", 0 );
	if ( cv->integer != last_init_sound ) {
		return qtrue;
	}

	if ( cv->integer ) {
		return qfalse;
	}

	return qfalse;
}

/*
==============
SNDDMA_GetDMAPos

return the current sample position (in mono samples read)
inside the recirculating dma buffer, so the mixing code will know
how many sample are required to fill it up.
===============
*/
int SNDDMA_GetDMAPos( void ) {
	MMTIME	mmtime;
	int		s;
	DWORD	dwWrite;

	if ( !dsound_init ) {
		return 0;
	}

	mmtime.wType = TIME_SAMPLES;
	pDSBuf->lpVtbl->GetCurrentPosition(pDSBuf, &mmtime.u.sample, &dwWrite);

	s = mmtime.u.sample;

	s >>= sample16;

	s &= (dma.samples-1);

	return s;
}

/*
==============
SNDDMA_BeginPainting

Makes sure dma.buffer is valid
===============
*/
void SNDDMA_BeginPainting( void ) {
	int		reps;
	DWORD	dwSize2;
	DWORD	*pbuf, *pbuf2;
	HRESULT	hresult;
	DWORD	dwStatus;

	if ( !pDSBuf ) {
		return;
	}

	// if the buffer was lost or stopped, restore it and/or restart it
	if ( pDSBuf->lpVtbl->GetStatus (pDSBuf, &dwStatus) != DS_OK ) {
		Com_Printf ("Couldn't get sound buffer status\n");
	}

	if (dwStatus & DSBSTATUS_BUFFERLOST)
		pDSBuf->lpVtbl->Restore (pDSBuf);

	if (!(dwStatus & DSBSTATUS_PLAYING))
		pDSBuf->lpVtbl->Play(pDSBuf, 0, 0, DSBPLAY_LOOPING);

	// lock the dsound buffer

	reps = 0;
	dma.buffer = NULL;

	while ((hresult = pDSBuf->lpVtbl->Lock(pDSBuf, 0, gSndBufSize, &pbuf, &locksize,
								   &pbuf2, &dwSize2, 0)) != DS_OK)
	{
		if (hresult != DSERR_BUFFERLOST)
		{
			Com_Printf( "SNDDMA_BeginPainting: Lock failed with error '%s'\n", DSoundError( hresult ) );
			S_Shutdown ( qtrue );
			return;
		}
		else
		{
			pDSBuf->lpVtbl->Restore( pDSBuf );
		}

		if (++reps > 2)
			return;
	}
	dma.buffer = (unsigned char *)pbuf;
}

/*
==============
SNDDMA_Submit

Send sound to device if buffer isn't really the dma buffer
Also unlocks the dsound buffer
===============
*/
void SNDDMA_Submit( void ) {
    // unlock the dsound buffer
	if ( pDSBuf ) {
		pDSBuf->lpVtbl->Unlock(pDSBuf, dma.buffer, locksize, NULL, 0);
	}
}

__inline void S_MILES_ReleaseMP3Memory( void ) {
	if ( s_mp3Buffer ) {
		AIL_end_sample( s_mp3Sample );
		Z_Free( s_mp3Buffer );
		s_mp3Buffer = NULL;
	}
}

qboolean S_MILES_PlayMP3File( const char *name ) {
	void		*buffer;
	qboolean	result;

	result = qfalse;

	S_MILES_ReleaseMP3Memory();

	if ( s_mp3Sample ) {
		s_mp3Length = FS_ReadFile( name, &buffer );
		if ( s_mp3Length > 0 ) {
			s_mp3Buffer = Z_TagMalloc( s_mp3Length, TAG_SOUND );
			memcpy( s_mp3Buffer, buffer, s_mp3Length );
			FS_FreeFile( buffer );

			AIL_init_sample( s_mp3Sample );
			if ( !AIL_set_named_sample_file( s_mp3Sample, ".mp3", s_mp3Buffer, s_mp3Length, 0 ) ) {
				Com_Printf( "Could not setup mp3 file!" );
				return qfalse;
			}

			AIL_set_sample_loop_count( s_mp3Sample, 0 );
			AIL_start_sample( s_mp3Sample );
			Com_Printf( "Playing mp3 - %s\n", name );
			result = qtrue;
		}
	}

	return result;
}

qboolean S_MILES_Preload_MP3File( const char *name ) {
	void		*buffer;
	qboolean	result;

	result = qfalse;

	S_MILES_ReleaseMP3Memory();

	if ( s_mp3Sample ) {
		s_mp3Length = FS_ReadFile( name, &buffer );
		if ( s_mp3Length > 0 ) {
			s_mp3Buffer = Z_TagMalloc( s_mp3Length, TAG_SOUND );
			memcpy( s_mp3Buffer, buffer, s_mp3Length );
			FS_FreeFile( buffer );
			result = qtrue;
		}
	}

	return result;
}

void S_PlayMP3_f( void ) {
	if ( Cmd_Argc() != 2 ) {
		Com_Printf( "playmp3 <mp3 file>\n" );
		return;
	}

	if ( !S_MILES_PlayMP3File( Cmd_Argv( 1 ) ) ) {
		Com_Printf( "Could not start mp3 - %s\n", Cmd_Argv( 1 ) );
	}
}

void S_StopMP3_f( void ) {
	if ( s_mp3Buffer && s_mp3Sample ) {
		AIL_end_sample( s_mp3Sample );
	}
}

int S_MILES_Get3DSampleLengthMs( H3DSAMPLE *handle ) {
	float	ms;

	ms = ( float )AIL_3D_sample_length( *handle ) / s_milesWaveFormat.wf.nSamplesPerSec * 1000.0;

	return ms;
}

void S_MILES_SetupWaveFormat( PCMWAVEFORMAT *format ) {
	format->wf.wFormatTag = WAVE_FORMAT_PCM;
	format->wf.nChannels = 2;

	if ( s_khz->integer == 11 ) {
		format->wf.nSamplesPerSec = 11025;
	} else if ( s_khz->integer == 44 ) {
		format->wf.nSamplesPerSec = 44100;
	} else {
		format->wf.nSamplesPerSec = 22050;
	}

	if ( s_loadas8bit->integer == 1 ) {
		format->wBitsPerSample = 8;
	} else {
		format->wBitsPerSample = 16;
	}

	format->wf.nBlockAlign = format->wf.nChannels * format->wBitsPerSample / 8;
	format->wf.nAvgBytesPerSec = format->wf.nSamplesPerSec*format->wf.nBlockAlign;
}

void S_MILES_Open3DProvider( const char *name, milesProvider_t *provider, qboolean quiet ) {
	int		type;
	HPROVIDER	handle;
	char	*providerName;
	HPROENUM	next;
	int		samples;
	char	search[ 100 ];

	providerName = NULL;
	next = HPROENUM_FIRST;
	handle = 0;
	samples = MAX_MILES_CHANNELS;
	type = PROVIDER_NONE;

	if ( !Q_stricmp( name, "software" ) ) {
		strcpy( search, "miles" );
		type = PROVIDER_SOFTWARE;
	} else if ( !Q_stricmp( name, "dolby" ) ) {
		strcpy( search, "dolby" );
		type = PROVIDER_DOLBY;
	} else if ( !Q_stricmp( name, "A3D" ) ) {
		strcpy( search, "Aureal A3D Interactive" );
		type = PROVIDER_A3D;
	} else if ( !Q_stricmp( name, "EAX" ) ) {
		strcpy( search, "Creative Labs EAX (TM)" );
		type = PROVIDER_EAX;
	} else if ( !Q_stricmp( name, "EAX2" ) ) {
		strcpy( search, "Creative Labs EAX 2" );
		type = PROVIDER_EAX2;
	} else {
		strcpy( search, "unknown" );
	}

	while ( AIL_enumerate_3D_providers( &next, &handle, &providerName ) ) {
		if ( !Q_stricmpn( providerName, search, strlen( search ) ) ) {
			if ( type == PROVIDER_SOFTWARE || type == PROVIDER_DOLBY ) {
				AIL_set_3D_provider_preference( handle, "Maximum supported samples", ( float * )&samples );
			}

			if ( !AIL_open_3D_provider( handle ) ) {
				Com_Printf( "%s provider opened.\n", providerName );
				provider->handle = handle;
				provider->type = type;

				if ( type == PROVIDER_SOFTWARE || type == PROVIDER_DOLBY || type == PROVIDER_EAX || type == PROVIDER_EAX2 ) {
					provider->reverb_supported = 1;
				} else {
					provider->reverb_supported = 0;
					if ( s_reverbEnabled ) {
						Com_Printf( "Reverb turned on but not supported by this provider.\n", providerName );
					}
				}
			} else if ( !quiet ) {
				Com_Printf( "Error opening 3D provider - %s\n", AIL_last_error() );
			}
			return;
		}
	}

	Com_Printf( "Could not find 3D provider %s\n", name );
}

void S_MILES_AutoSelect3DProvider( milesProvider_t *provider ) {
	if ( Q_stricmp( Cvar_VariableString( "arch" ), "winnt" ) ) {
		S_MILES_Open3DProvider( "eax2", provider, qtrue );
		if ( provider->handle ) {
			Cvar_Set( "s_milesdriver", "eax2" );
			Cvar_Set( "s_reverb", "1" );
			s_reverbEnabled = 1;
			return;
		}

		S_MILES_Open3DProvider( "eax", provider, qtrue );
		if ( provider->handle ) {
			Cvar_Set( "s_milesdriver", "eax" );
			Cvar_Set( "s_reverb", "1" );
			s_reverbEnabled = 1;
			return;
		}

		S_MILES_Open3DProvider( "a3d", provider, qtrue );
		if ( provider->handle ) {
			Cvar_Set( "s_milesdriver", "a3d" );
			return;
		}

		Cvar_Set( "s_reverb", "0" );
		s_reverbEnabled = 0;
	}
}

void S_MILES_Select3DProvider( const char *name, milesProvider_t *provider ) {
	if ( !Q_stricmp( name, "auto" ) ) {
		S_MILES_AutoSelect3DProvider( provider );
	} else {
		S_MILES_Open3DProvider( name, provider, qfalse );
	}

	if ( !provider->handle ) {
		S_MILES_Open3DProvider( "software", provider, qfalse );
		Cvar_Set( "s_milesdriver", "software" );
	}
}

HDIGDRIVER S_MILES_OpenDigitalDriver( void ) {
	HDIGDRIVER	driver;
	char	str[ 128 ];

	driver = 0;

	S_MILES_SetupWaveFormat( &s_milesWaveFormat );
	dma.channels = 2;
	dma.samplebits = s_milesWaveFormat.wBitsPerSample;
	dma.speed = s_milesWaveFormat.wf.nSamplesPerSec;

	AIL_set_preference( 15, 0 );
	if ( !Q_stricmp( s_milesdriver->string, "dolby" ) ) {
		AIL_set_preference( 1, 71 );
	} else {
		AIL_set_preference( 1, 39 );
	}

	if ( !AIL_waveOutOpen( &driver, 0, -1, &s_milesWaveFormat ) ) {
		Com_Printf( "Sound opened using Direct Sound\n" );
	} else {
		Com_Printf( "Error opening Direct Sound - %s\n", AIL_last_error() );
		if ( driver ) {
			AIL_waveOutClose( driver );
			driver = 0;
		}
	}

	strcpy( str, "Device: " );
	AIL_digital_configuration( driver, 0, 0, str + strlen( str ) );

	if ( !driver || strstr( str, "Emulated" ) ) {
		if ( driver ) {
			Com_Printf( "Direct Sound is being emulated\n" );
		}

		AIL_waveOutClose( driver );
		AIL_set_preference( 15, 1 );

		if ( !AIL_waveOutOpen( &driver, 0, -1, &s_milesWaveFormat ) ) {
			Com_Printf( "Sound opened using Wave Out\n" );
		} else {
			Com_Printf( "Error opening Wave Out - %s\n", AIL_last_error() );
			if ( driver ) {
				AIL_waveOutClose( driver );
				driver = 0;
			}
		}
	}

	return driver;
}

void S_MILES_PauseSounds( void ) {
	int		i;

	if ( !s_soundStarted || !USE_MILES ) {
		return;
	}

	s_soundPaused = 1;

	for ( i = 0; i < MAX_MILES_CHANNELS; i++ ) {
		if ( AIL_3D_sample_status( s_milesChannels[ i ].handle ) == SMP_PLAYING ) {
			AIL_stop_3D_sample( s_milesChannels[ i ].handle );
			s_milesChannels[ i ].state = 3;
		}
	}

	for ( i = 0; i < MAX_DIALOG_CHANNELS; i++ ) {
		if ( AIL_sample_status( s_dialogChannels[ i ].handle ) == SMP_PLAYING ) {
			AIL_stop_sample( s_dialogChannels[ i ].handle );
			s_dialogChannels[ i ].state = 3;
		}
	}
}

void S_MILES_ResumeSounds( void ) {
	int		i;

	if ( !s_soundStarted || !USE_MILES ) {
		return;
	}

	for ( i = 0; i < MAX_MILES_CHANNELS; i++ ) {
		if ( s_milesChannels[ i ].state == 3 ) {
			AIL_resume_3D_sample( s_milesChannels[ i ].handle );
			s_milesChannels[ i ].state = 2;
		}
	}

	for ( i = 0; i < MAX_DIALOG_CHANNELS; i++ ) {
		if ( s_dialogChannels[ i ].state == 3 ) {
			AIL_resume_sample( s_dialogChannels[ i ].handle );
			s_dialogChannels[ i ].state = 2;
		}
	}

	s_soundPaused = 0;
}

void S_MILES_Activate( int value ) {
	if ( AIL_set_digital_master_volume && s_milesDigitalDriver ) {
		if ( value ) {
			if ( !s_milesActive ) {
				AIL_set_digital_master_volume( s_milesDigitalDriver, s_milesSavedVolume );
			}
		} else {
			if ( s_milesActive ) {
				s_milesSavedVolume = AIL_digital_master_volume( s_milesDigitalDriver );
			}

			AIL_set_digital_master_volume( s_milesDigitalDriver, 0 );
		}
	}

	s_milesActive = value;
}

int S_MILES_PickChannel( int entnum, int entchannel ) {
	milesChannel_t		*ch;
	int					ch_idx;
	int					first_to_die;
	int					status;

	if ( entchannel < 0 ) {
		Com_Error( ERR_DROP, "S_MILES_PickChannel: entchannel<0" );
	}

	first_to_die = -1;

	for ( ch_idx = 0; ch_idx < MAX_MILES_CHANNELS; ch_idx++ ) {
		ch = &s_milesChannels[ ch_idx ];

		if ( entchannel && ch->entnum == entnum && ch->entchannel == entchannel ) {
			return ch_idx;
		}

		if ( AIL_3D_sample_status( ch->handle ) == SMP_PLAYING || ch->state == 1 ) {
			status = SMP_PLAYING;
		} else {
			status = SMP_DONE;
		}

		if ( ch->entnum == listener_number && entnum != listener_number && status == SMP_PLAYING ) {
			continue;
		}

		if ( status == SMP_DONE && first_to_die == -1 ) {
			first_to_die = ch_idx;
		}
	}

	return first_to_die;
}

void S_MILES_ResetLoopingSounds( void ) {
	int		i;

	for ( i = 0; i < MAX_LOOP_SOUNDS; i++ ) {
		s_milesLoopSounds[ i ].active = 0;
		s_milesLoopSounds[ i ].playing = 0;
		s_milesLoopSounds[ i ].sfx = NULL;
	}
}

void S_MILES_ClearLoopingSounds( void ) {
	int		i;

	for ( i = 0; i < MAX_LOOP_SOUNDS; i++ ) {
		s_milesLoopSounds[ i ].active = 0;
	}
}

void S_MILES_ClearLoopSoundFlags( void ) {
	int		i;

	for ( i = 0; i < MAX_LOOP_SOUNDS; i++ ) {
		s_milesLoopSounds[ i ].playing = 0;
	}
}

void S_MILES_AddLoopingSound( const vec3_t origin, const vec3_t velocity, int sfxHandle, float volume, float min_dist ) {
	sfx_t				*sfx;
	milesLoopSound_t	*ls;
	milesLoopSound_t	*l;
	int					i;
	int					index;

	sfx = &s_knownSfx[ sfxHandle ];
	if ( !sfx->soundLength ) {
		return;
	}

	index = -1;
	for ( i = 0; i < MAX_LOOP_SOUNDS; i++ ) {
		if ( s_milesLoopSounds[ i ].sfx == sfx && !s_milesLoopSounds[ i ].active ) {
			index = i;
			break;
		}
	}

	if ( index == -1 ) {
		for ( i = 0; i < MAX_LOOP_SOUNDS; i++ ) {
			if ( !s_milesLoopSounds[ i ].sfx && !s_milesLoopSounds[ i ].active ) {
				s_milesLoopSounds[ i ].playing = 0;
				index = i;
				break;
			}
		}
	}

	if ( index != -1 ) {
		ls = &s_milesLoopSounds[ index ];
		ls->origin[ 0 ] = -origin[ 0 ];
		ls->origin[ 1 ] = origin[ 2 ];
		ls->origin[ 2 ] = -origin[ 1 ];
		ls->velocity[ 0 ] = -velocity[ 0 ] / 52.49 / 500.0;
		ls->velocity[ 1 ] = velocity[ 2 ] / 52.49 / 500.0;
		ls->velocity[ 2 ] = -velocity[ 1 ] / 52.49 / 500.0;
		ls->sfx = sfx;
		ls->start_time = cls.realtime;
		ls->active = 1;
		ls->base_volume = volume;
		ls->min_dist = min_dist;
		if ( velocity[ 0 ] == 0 && velocity[ 1 ] == 0 && velocity[ 2 ] == 0 ) {
			ls->stationary = 1;
		} else {
			ls->stationary = 0;
		}

		if ( !ls->stationary ) {
			return;
		}

		for ( i = 0; i < MAX_LOOP_SOUNDS; i++ ) {
			l = &s_milesLoopSounds[ i ];
			if ( l->sfx == sfx && l->active ) {
				ls->start_time = l->start_time;
				if ( l->playing ) {
					ls->playing = 1;
					ls->channel = l->channel;
				}
			}
		}
	} else if ( cls.realtime >= s_loopWarningTime ) {
		Com_DPrintf( "Too many looping sounds\n" );
		s_loopWarningTime = cls.realtime + 1000;
	}
}

void S_MILES_SetChannelReverb( int channel, unsigned int roomType, float level ) {
	float	value;
	H3DSAMPLE	*p;

	if ( channel >= s_milesProvider.max_samples ) {
		return;
	}

	if ( roomType > 25 ) {
		return;
	}

	if ( !s_reverbEnabled || !s_milesProvider.reverb_supported ) {
		level = 0.0f;
	}

	p = &s_milesChannels[ channel ].handle;

	if ( s_milesProvider.type == PROVIDER_EAX ) {
		AIL_set_3D_sample_effects_level( *p, -1.0f );
	} else if ( s_milesProvider.type == PROVIDER_SOFTWARE || s_milesProvider.type == PROVIDER_DOLBY ) {
		value = s_roomEffectVolumes[ roomType ] * level;
		AIL_set_3D_sample_preference( *p, "Effect volume", &value );
	} else if ( s_milesProvider.type != PROVIDER_A3D ) {
		AIL_set_3D_sample_effects_level( *p, level );
	}
}

void S_MILES_SetReverb( int roomType, float level ) {
	float	value;

	s_reverbRoomType = roomType;
	s_reverbLevel = level;

	if ( !s_reverbEnabled || !s_milesProvider.reverb_supported ) {
		return;
	}

	s_reverbApplied = 1;
	AIL_set_3D_room_type( s_milesProvider.handle, roomType );

	if ( s_milesProvider.type == PROVIDER_EAX ) {
		AIL_3D_provider_attribute( s_milesProvider.handle, "EAX effect volume", &value );
		value = s_reverbLevel * value;
		AIL_set_3D_provider_preference( s_milesProvider.handle, "EAX effect volume", &value );
	}
}

void S_MILES_StopSound( int entnum, int entchannel ) {
	milesChannel_t		*ch;
	dialogChannel_t		*st;
	int					i;

	for ( i = 0; i < MAX_MILES_CHANNELS; i++ ) {
		ch = &s_milesChannels[ i ];
		if ( ch->entnum == entnum && ch->entchannel == entchannel ) {
			if ( s_show_sounds->integer > 0 ) {
				Com_DPrintf( "%d - stopped sound - %s\n", cl.serverTime, ch->thesfx->soundName );
			}
			AIL_end_3D_sample( ch->handle );
			ch->state = 0;
			return;
		}
	}

	for ( i = 0; i < MAX_DIALOG_CHANNELS; i++ ) {
		st = &s_dialogChannels[ i ];
		if ( st->entnum == entnum && st->entchannel == entchannel ) {
			if ( s_show_sounds->integer > 0 ) {
				Com_DPrintf( "%d - stopped dialog\n", cl.serverTime );
			}
			AIL_stop_sample( st->handle );
			st->state = 0;
			return;
		}
	}
}

void S_MILES_StopAllSounds( qboolean stopMusic );

__declspec( dllexport ) cdapfn_t CDAPFN0506_S_MILES_StopAllSounds = { CDAPFN_MAGIC, 3, sizeof( cdapfn_t ), ( void ( * )( void ) )S_MILES_StopAllSounds, 2, { 0 }, 1 };

void S_MILES_StopAllSounds( qboolean stopMusic ) {
	int					i;
	milesChannel_t		*ch;
	dialogChannel_t		*st;

	if ( !s_soundStarted ) {
		return;
	}

	S_MILES_ResetLoopingSounds();

	for ( i = 0; i < MAX_MILES_CHANNELS; i++ ) {
		ch = &s_milesChannels[ i ];
		AIL_stop_3D_sample( ch->handle );
		ch->state = 0;
	}

	if ( stopMusic ) {
		MUSIC_FreeAllSongs();
	}

	for ( i = 0; i < MAX_DIALOG_CHANNELS; i++ ) {
		st = &s_dialogChannels[ i ];
		AIL_stop_sample( st->handle );
		st->state = 0;
	}

	if ( !CDAPFN0506_S_MILES_StopAllSounds.type ) {
		CDAPFN0506_S_MILES_StopAllSounds.func();
	}
}

qboolean S_MILES_UnderInstanceLimit( sfx_t *sfx ) {
	sfxinfo_t			*info;
	int					i;
	int					count;

	count = 0;
	info = &sfx_infos[ sfx->info_index ];

	if ( info->maxnumber < 0 ) {
		return qtrue;
	}

	for ( i = 0; i < MAX_MILES_CHANNELS; i++ ) {
		if ( s_milesChannels[ i ].thesfx && !strcmp( s_milesChannels[ i ].thesfx->soundName, sfx->soundName )
			&& ( AIL_3D_sample_status( s_milesChannels[ i ].handle ) == SMP_PLAYING || s_milesChannels[ i ].state == 1 ) ) {
			count++;
		}
	}

	return count < info->maxnumber;
}

qboolean S_MILES_WithinQuarterDistance( const vec3_t a, const vec3_t b, float dist ) {
	vec3_t	d;

	VectorSubtract( a, b, d );
	if ( VectorLength( d ) >= dist * 0.25 ) {
		return qfalse;
	}

	return qtrue;
}

void S_PrintInfo( void ) {
	Com_Printf( "----- Sound Info -----\n" );
	if ( !s_soundStarted ) {
		Com_Printf( "sound system not started\n" );
	} else {
		if ( USE_MILES ) {
			Com_Printf( "driver - %s\n", s_milesdriver->string );
			switch ( s_speaker_type->integer ) {
			case 0:
				Com_Printf( "speaker setup - 2 speakers\n" );
				break;
			case 1:
				Com_Printf( "speaker setup - headphones\n" );
				break;
			case 2:
				Com_Printf( "speaker setup - surround sound\n" );
				break;
			case 3:
				Com_Printf( "speaker setup - 4 speakers\n" );
				break;
			}
			if ( s_reverb->integer ) {
				Com_Printf( "reverb - ON\n" );
			} else {
				Com_Printf( "reverb - OFF\n" );
			}
			Com_Printf( "samplebits - %d\n", dma.samplebits );
			Com_Printf( "speed - %d\n", dma.speed );
			if ( s_loadas8bit->integer ) {
				Com_Printf( "Forcing all sounds to 8 bit\n" );
			}
		} else {
			Com_Printf( "%5d stereo\n", dma.channels - 1 );
			Com_Printf( "%5d samples\n", dma.samples );
			Com_Printf( "%5d samplebits\n", dma.samplebits );
			Com_Printf( "%5d submission_chunk\n", dma.submission_chunk );
			Com_Printf( "%5d speed\n", dma.speed );
			Com_Printf( "0x%x dma buffer\n", dma.buffer );
			if ( s_loadas8bit->integer ) {
				Com_Printf( "Forcing all sounds to 8 bit\n" );
			}
		}
	}
	Com_Printf( "----------------------\n" );
}

void S_DumpInfo( void ) {
	int					i;
	milesChannel_t		*ch;

	for ( i = 0; i < MAX_MILES_CHANNELS; i++ ) {
		ch = &s_milesChannels[ i ];
		if ( AIL_3D_sample_status( ch->handle ) == SMP_PLAYING && ch->thesfx && ch->thesfx->soundName ) {
			Com_Printf( "channel %d - %s\n", i, ch->thesfx->soundName );
		}
	}
}

void setup_QUAKE_sound_interface( void ) {
	S_real_StartSound = S_QUAKE_StartSound;
	S_real_ClearLoopingSounds = S_QUAKE_ClearLoopingSounds;
	S_real_AddLoopingSound = S_QUAKE_AddLoopingSound;
	S_real_Respatialize = S_QUAKE_Respatialize;
	S_real_StopAllSounds = S_QUAKE_StopAllSounds;
	S_real_Update = S_QUAKE_Update;
	S_real_StopSound = S_QUAKE_StopSound;
	S_real_SetReverb = NULL;
}

#define MILES_PROC( var, name )		*( FARPROC * )&var = GetProcAddress( s_milesLibrary, name )

qboolean S_MILES_LoadLibrary( void ) {
	cvar_t		*basepath;
	char		libName[ MAX_PATH ];
	const char	*dll;
	const char	*altDll;

	if ( s_milesLibrary ) {
		return qtrue;
	}

	dll = "/snddrivers/mss32.dll";
	basepath = Cvar_Get( "fs_basepath", Sys_DefaultBasePath(), CVAR_INIT );
	if ( strlen( basepath->string ) + strlen( dll ) < MAX_PATH ) {
		strcpy( libName, basepath->string );
		strcat( libName, dll );
	} else {
		strcpy( libName, dll );
	}

	s_milesLibrary = LoadLibrary( libName );
	if ( !s_milesLibrary ) {
		altDll = "/mss32.dll";
		if ( strlen( basepath->string ) + strlen( dll ) < MAX_PATH ) {
			strcpy( libName, basepath->string );
			strcat( libName, altDll );
		} else {
			strcpy( libName, altDll );
		}

		s_milesLibrary = LoadLibrary( libName );
	}

	if ( s_milesLibrary ) {
		MILES_PROC( AIL_start_sample, "_AIL_start_sample@4" );
		MILES_PROC( AIL_stop_sample, "_AIL_stop_sample@4" );
		MILES_PROC( AIL_set_sample_loop_count, "_AIL_set_sample_loop_count@8" );
		MILES_PROC( AIL_set_named_sample_file, "_AIL_set_named_sample_file@20" );
		MILES_PROC( AIL_end_sample, "_AIL_end_sample@4" );
		MILES_PROC( AIL_last_error, "_AIL_last_error@0" );
		MILES_PROC( AIL_open_3D_provider, "_AIL_open_3D_provider@4" );
		MILES_PROC( AIL_enumerate_3D_providers, "_AIL_enumerate_3D_providers@12" );
		MILES_PROC( AIL_waveOutClose, "_AIL_waveOutClose@4" );
		MILES_PROC( AIL_digital_configuration, "_AIL_digital_configuration@16" );
		MILES_PROC( AIL_waveOutOpen, "_AIL_waveOutOpen@16" );
		MILES_PROC( AIL_set_preference, "_AIL_set_preference@8" );
		MILES_PROC( AIL_init_sample, "_AIL_init_sample@4" );
		MILES_PROC( AIL_allocate_sample_handle, "_AIL_allocate_sample_handle@4" );
		MILES_PROC( AIL_open_3D_listener, "_AIL_open_3D_listener@4" );
		MILES_PROC( AIL_allocate_3D_sample_handle, "_AIL_allocate_3D_sample_handle@4" );
		MILES_PROC( AIL_3D_provider_attribute, "_AIL_3D_provider_attribute@12" );
		MILES_PROC( AIL_set_digital_master_volume, "_AIL_set_digital_master_volume@8" );
		MILES_PROC( AIL_digital_master_volume, "_AIL_digital_master_volume@4" );
		MILES_PROC( AIL_startup, "_AIL_startup@0" );
		MILES_PROC( AIL_shutdown, "_AIL_shutdown@0" );
		MILES_PROC( AIL_close_3D_provider, "_AIL_close_3D_provider@4" );
		MILES_PROC( AIL_close_3D_listener, "_AIL_close_3D_listener@4" );
		MILES_PROC( AIL_release_3D_sample_handle, "_AIL_release_3D_sample_handle@4" );
		MILES_PROC( AIL_end_3D_sample, "_AIL_end_3D_sample@4" );
		MILES_PROC( AIL_release_sample_handle, "_AIL_release_sample_handle@4" );
		MILES_PROC( AIL_digital_handle_release, "_AIL_digital_handle_release@4" );
		MILES_PROC( AIL_digital_handle_reacquire, "_AIL_digital_handle_reacquire@4" );
		MILES_PROC( AIL_3D_sample_status, "_AIL_3D_sample_status@4" );
		MILES_PROC( AIL_set_3D_position, "_AIL_set_3D_position@16" );
		MILES_PROC( AIL_set_3D_velocity_vector, "_AIL_set_3D_velocity_vector@16" );
		MILES_PROC( AIL_set_3D_sample_distances, "_AIL_set_3D_sample_distances@12" );
		MILES_PROC( AIL_set_3D_sample_file, "_AIL_set_3D_sample_file@8" );
		MILES_PROC( AIL_stop_3D_sample, "_AIL_stop_3D_sample@4" );
		MILES_PROC( AIL_start_3D_sample, "_AIL_start_3D_sample@4" );
		MILES_PROC( AIL_set_3D_sample_volume, "_AIL_set_3D_sample_volume@8" );
		MILES_PROC( AIL_set_3D_sample_loop_count, "_AIL_set_3D_sample_loop_count@8" );
		MILES_PROC( AIL_set_3D_sample_offset, "_AIL_set_3D_sample_offset@8" );
		MILES_PROC( AIL_3D_position, "_AIL_3D_position@16" );
		MILES_PROC( AIL_set_3D_orientation, "_AIL_set_3D_orientation@28" );
		MILES_PROC( AIL_set_3D_sample_preference, "_AIL_set_3D_sample_preference@12" );
		MILES_PROC( AIL_digital_CPU_percent, "_AIL_digital_CPU_percent@4" );
		MILES_PROC( AIL_set_3D_sample_loop_block, "_AIL_set_3D_sample_loop_block@12" );
		MILES_PROC( AIL_set_sample_ms_position, "_AIL_set_sample_ms_position@8" );
		MILES_PROC( AIL_set_3D_provider_preference, "_AIL_set_3D_provider_preference@12" );
		MILES_PROC( AIL_sample_status, "_AIL_sample_status@4" );
		MILES_PROC( AIL_set_sample_volume, "_AIL_set_sample_volume@8" );
		MILES_PROC( AIL_sample_ms_position, "_AIL_sample_ms_position@12" );
		MILES_PROC( AIL_active_sample_count, "_AIL_active_sample_count@4" );
		MILES_PROC( AIL_set_3D_speaker_type, "_AIL_set_3D_speaker_type@8" );
		MILES_PROC( AIL_set_3D_sample_occlusion, "_AIL_set_3D_sample_occlusion@8" );
		MILES_PROC( AIL_set_3D_sample_obstruction, "_AIL_set_3D_sample_obstruction@8" );
		MILES_PROC( AIL_set_3D_room_type, "_AIL_set_3D_room_type@8" );
		MILES_PROC( AIL_set_3D_sample_effects_level, "_AIL_set_3D_sample_effects_level@8" );
		MILES_PROC( AIL_3D_sample_attribute, "_AIL_3D_sample_attribute@12" );
		MILES_PROC( AIL_set_sample_loop_block, "_AIL_set_sample_loop_block@12" );
		MILES_PROC( AIL_set_sample_position, "_AIL_set_sample_position@8" );
		MILES_PROC( AIL_sample_granularity, "_AIL_sample_granularity@4" );
		MILES_PROC( AIL_sample_playback_rate, "_AIL_sample_playback_rate@4" );
		MILES_PROC( AIL_resume_sample, "_AIL_resume_sample@4" );
		MILES_PROC( AIL_set_sample_pan, "_AIL_set_sample_pan@8" );
		MILES_PROC( AIL_3D_sample_length, "_AIL_3D_sample_length@4" );
		MILES_PROC( AIL_resume_3D_sample, "_AIL_resume_3D_sample@4" );

		return qtrue;
	}

	return qfalse;
}

void S_MILES_FreeLibrary( void ) {
	FreeLibrary( s_milesLibrary );
	s_milesLibrary = NULL;
}

void MUSIC_LoadSoundtrack_f( void ) {
	if ( Cmd_Argc() != 2 ) {
		Com_Printf( "loadsoundtrack <sound track file>\n" );
		return;
	}

	MUSIC_LoadSoundtrackFile( Cmd_Argv( 1 ) );
	MUSIC_RegisterSongs();
}

int MUSIC_CurrentSongChannel( void ) {
	int i;
	int channel;

	channel = -1;
	if ( USE_MILES ) {
		for ( i = 0; i < 2; i++ ) {
			if ( ( AIL_sample_status( s_musicChannels[i].handle ) == SMP_PLAYING ||
					 AIL_sample_status( s_musicChannels[i].handle ) == SMP_PLAYINGBUTRELEASED ) &&
				s_musicChannels[i].song == music_currentsong ) {
				channel = i;
			}
		}
	}

	return channel;
}

void MUSIC_StopChannel( int channel ) {
	music_channel_t	*ch;

	if ( !USE_MILES ) {
		return;
	}

	ch = &s_musicChannels[channel];

	if ( ( AIL_sample_status( ch->handle ) != SMP_PLAYING ) && ( AIL_sample_status( ch->handle ) != SMP_PLAYINGBUTRELEASED ) ) {
		return;
	}

	if ( music_songs[ ch->song ].flags & SONG_RESTART ) {
		music_songs[ ch->song ].position = 0;
	} else {
		AIL_sample_ms_position( ch->handle, 0, &music_songs[ ch->song ].position );
	}

	AIL_end_sample( ch->handle );
	ch->active = 0;
}

qboolean MUSIC_PlaySong( const char *name ) {
	int					song;
	int					channel;
	int					i;
	qboolean			crossfade;
	music_song_t		*s;
	music_channel_t		*ch;
	unsigned int		start;
	int					rate;

	crossfade = qfalse;

	if ( USE_MILES ) {
		song = MUSIC_FindSong( name );
		if ( song != -1 ) {
			s = &music_songs[ song ];

			if ( MUSIC_Playing() && song == music_currentsong ) {
				return qtrue;
			}

			channel = MUSIC_CurrentSongChannel();
			music_currentsong = song;

			if ( channel != -1 ) {
				if ( s->flags & SONG_INTERRUPT ) {
					MUSIC_StopChannel( channel );
				} else {
					s_musicChannels[ channel ].fading = 2;
					s_musicChannels[ channel ].fade_time = s->fadetime;
					s_musicChannels[ channel ].fade_start = cls.realtime;
					crossfade = qtrue;
				}
			}

			i = 0;
			if ( crossfade ) {
				i = ( channel == 0 );
			}

			ch = &s_musicChannels[ i ];

			if ( AIL_sample_status( ch->handle ) == SMP_PLAYING || AIL_sample_status( ch->handle ) == SMP_PLAYINGBUTRELEASED ) {
				MUSIC_StopChannel( i );
			}

			AIL_init_sample( ch->handle );
			if ( !AIL_set_named_sample_file( ch->handle, ".mp3", s->sfx->data, s->sfx->soundLength, 0 ) ) {
				Com_DPrintf( "Could not setup mp3 file!" );
				return qfalse;
			}

			ch->song = song;
			ch->active = 1;

			rate = AIL_sample_playback_rate( ch->handle );
			start = rate * AIL_sample_granularity( ch->handle ) * 0.063;

			if ( !s->position ) {
				AIL_set_sample_position( ch->handle, start );
			} else {
				AIL_set_sample_ms_position( ch->handle, s->position );
			}

			if ( s->flags & SONG_LOOP ) {
				AIL_set_sample_loop_count( ch->handle, 0 );
				AIL_set_sample_loop_block( ch->handle, start, -1 );
				ch->looping = 1;
			} else {
				AIL_set_sample_loop_count( ch->handle, 1 );
				ch->looping = 0;
			}

			if ( crossfade ) {
				ch->fading = 1;
				ch->fade_time = s->fadetime;
				AIL_set_sample_volume( ch->handle, 0 );
				ch->fade_start = cls.realtime;
			} else {
				ch->fading = 0;
				AIL_set_sample_volume( ch->handle, s_musicVolume->value * s->volume * 127.0 );
			}

			AIL_resume_sample( ch->handle );
		}
	}

	return qtrue;
}

void MUSIC_UpdateMusicVolumes( void ) {
	music_channel_t		*ch;
	int					i;
	float				volume;
	float				current;

	if ( s_musicVolume->modified || music_volume_changed ) {
		s_musicVolume->modified = qfalse;
		music_volume_changed = 0;

		for ( i = 0; i < 2; i++ ) {
			ch = &s_musicChannels[ i ];
			if ( ( AIL_sample_status( ch->handle ) == SMP_PLAYING || AIL_sample_status( ch->handle ) == SMP_PLAYINGBUTRELEASED ) && !ch->fading ) {
				AIL_set_sample_volume( ch->handle, music_songs[ ch->song ].volume * s_musicVolume->value * 127.0 * music_volume );
			}
		}
	}

	for ( i = 0; i < 2; i++ ) {
		ch = &s_musicChannels[ i ];
		if ( AIL_sample_status( ch->handle ) == SMP_PLAYING || AIL_sample_status( ch->handle ) == SMP_PLAYINGBUTRELEASED ) {
			if ( ch->fading == 1 ) {
				volume = music_songs[ ch->song ].volume * s_musicVolume->value;
				current = ( unsigned )( cls.realtime - ch->fade_start ) / ( ch->fade_time * 1000.0 ) * volume;
				if ( current > volume ) {
					AIL_set_sample_volume( ch->handle, volume * 127.0 * music_volume );
					ch->fading = 0;
				} else {
					AIL_set_sample_volume( ch->handle, current * 127.0 * music_volume );
				}
			} else if ( ch->fading == 2 ) {
				volume = music_songs[ ch->song ].volume * s_musicVolume->value;
				current = volume - ( unsigned )( cls.realtime - ch->fade_start ) / ( ch->fade_time * 1000.0 ) * volume;
				if ( current > 0 ) {
					AIL_set_sample_volume( ch->handle, current * 127.0 * music_volume );
				} else {
					MUSIC_StopChannel( i );
				}
			}
		}
	}
}

void MUSIC_CheckForStoppedSongs( void ) {
	int					total;
	int					current;
	int					i;
	music_song_t		*s;

	for ( i = 0; i < 2; i++ ) {
		if ( s_musicChannels[ i ].active && !s_musicChannels[ i ].looping ) {
			AIL_sample_ms_position( s_musicChannels[ i ].handle, &total, &current );
			s = &music_songs[ MUSIC_FindSong( MusicMood_NumToName( music_fallback_mood ) ) ];
			if ( s->fadetime * 1000.0 + current >= total || AIL_sample_status( s_musicChannels[ i ].handle ) != SMP_PLAYING ) {
				s_musicChannels[ i ].active = 0;
				MUSIC_SongEnded();
			}
		}
	}
}

int S_MILES_SpatializePan( const vec3_t origin, const vec3_t dir, const vec3_t target ) {
	vec3_t	v;
	float	dot;

	VectorSubtract( target, origin, v );
	VectorNormalize( v );

	dot = -DotProduct( dir, v );
	dot = dot * ( 1.0 - s_separation->value ) + s_separation->value;
	if ( dot < 0 ) {
		dot = 0;
	}

	return dot * 127.0;
}

void S_FadeSound( float time ) {
	float	start;

	if ( time != 0 ) {
		fading = 1;

		start = ( float )cls.realtime;
		s_fadeStartTime = start;
		s_fadeEndTime = time + start;
		s_fadeVolume = 1.0f;
	} else {
		fading = 0;
	}
}

float S_MILES_GetMasterVolume( void ) {
	if ( fading ) {
		return s_volume->value * s_fadeVolume;
	}

	return s_volume->value;
}


/*
==================
SNDDMA_Shutdown
==================
*/
void SNDDMA_Shutdown( void ) {
	int					i;
	milesChannel_t		*ch;

	if ( USE_MILES ) {
		if ( s_mp3Sample ) {
			AIL_end_sample( s_mp3Sample );
			AIL_release_sample_handle( s_mp3Sample );
			if ( s_mp3Buffer ) {
				Z_Free( s_mp3Buffer );
				s_mp3Buffer = NULL;
			}
		}

		music_currentsong = -1;
		S_MILES_ClearLoopSoundFlags();

		Cmd_RemoveCommand( "playmp3" );
		Cmd_RemoveCommand( "stopmp3" );
		Cmd_RemoveCommand( "loadsoundtrack" );
		Cmd_RemoveCommand( "playsong" );

		for ( i = 0; i < MAX_MILES_CHANNELS; i++ ) {
			ch = &s_milesChannels[ i ];
			if ( ch->handle ) {
				AIL_release_3D_sample_handle( ch->handle );
			}
		}

		if ( s_milesProvider.handle ) {
			AIL_close_3D_listener( s_milesProvider.listener );
			s_milesProvider.listener = 0;
			AIL_close_3D_provider( s_milesProvider.handle );
			s_milesProvider.handle = 0;
		}

		if ( s_milesExtraProvider.handle ) {
			AIL_close_3D_listener( s_milesExtraProvider.listener );
			s_milesExtraProvider.listener = 0;
			AIL_close_3D_provider( s_milesExtraProvider.handle );
			s_milesExtraProvider.handle = 0;
		}

		AIL_waveOutClose( s_milesDigitalDriver );
		s_milesDigitalDriver = 0;
		AIL_shutdown();
		S_MILES_FreeLibrary();
		return;
	}

	Com_DPrintf( "Shutting down sound system\n" );

	if ( pDS ) {
		Com_DPrintf( "Destroying DS buffers\n" );
		if ( pDS )
		{
			Com_DPrintf( "...setting NORMAL coop level\n" );
			pDS->lpVtbl->SetCooperativeLevel( pDS, g_wv.hWnd, DSSCL_NORMAL );
		}

		if ( pDSBuf )
		{
			Com_DPrintf( "...stopping and releasing sound buffer\n" );
			pDSBuf->lpVtbl->Stop( pDSBuf );
			pDSBuf->lpVtbl->Release( pDSBuf );
		}

		// only release primary buffer if it's not also the mixing buffer we just released
		if ( pDSPBuf && ( pDSBuf != pDSPBuf ) )
		{
			Com_DPrintf( "...releasing primary buffer\n" );
			pDSPBuf->lpVtbl->Release( pDSPBuf );
		}
		pDSBuf = NULL;
		pDSPBuf = NULL;

		dma.buffer = NULL;

		Com_DPrintf( "...releasing DS object\n" );
		pDS->lpVtbl->Release( pDS );
	}

	if ( hInstDS ) {
		Com_DPrintf( "...freeing DSOUND.DLL\n" );
		FreeLibrary( hInstDS );
		hInstDS = NULL;
	}

	pDS = NULL;
	pDSBuf = NULL;
	pDSPBuf = NULL;
	dsound_init = qfalse;
	memset ((void *)&dma, 0, sizeof (dma));
}

int SNDDMA_InitDS( void )
{
	HRESULT			hresult;
	qboolean		retried;
	DSBUFFERDESC	dsbuf;
	DSBCAPS			dsbcaps;
	WAVEFORMATEX	format;

	Com_Printf( "Initializing DirectSound\n");

	if ( !hInstDS )
	{
		Com_DPrintf( "...loading dsound.dll: " );

		hInstDS = LoadLibrary("dsound.dll");

		if (hInstDS == NULL)
		{
			Com_Printf ("failed\n");
			return 0;
		}

		Com_DPrintf ("ok\n");
		pDirectSoundCreate = ( HRESULT ( WINAPI * )( GUID FAR *, LPDIRECTSOUND FAR *, void FAR * ) )GetProcAddress(hInstDS,"DirectSoundCreate");

		if (!pDirectSoundCreate)
		{
			Com_Printf ("*** couldn't get DS proc addr ***\n");
			return 0;
		}
	}

	// Create IDirectSound using the primary sound device
	Com_DPrintf( "...creating DS object: " );
	retried = qfalse;
	while ( ( hresult = iDirectSoundCreate( NULL, &pDS, NULL ) ) != DS_OK )
	{
		if (hresult != DSERR_ALLOCATED)
		{
			Com_Printf( "failed\n" );
			return 0;
		}

		if ( retried )
		{
			Com_Printf ("failed, hardware already in use\n" );
			return 0;
		}

		Com_DPrintf( "retrying...\n" );
		Sleep( 3000 );
		retried = qtrue;
	}

	Com_DPrintf( "ok\n" );

	Com_DPrintf("...setting DSSCL_NORMAL coop level: " );

	if ( DS_OK != pDS->lpVtbl->SetCooperativeLevel( pDS, g_wv.hWnd, DSSCL_NORMAL ) )	{
		Com_Printf ("failed\n");
		SNDDMA_Shutdown ();
		return 0;
	}
	Com_DPrintf("ok\n" );


	// create the secondary buffer we'll actually work with
	dma.channels = 2;
	dma.samplebits = 16;

	if (s_khz->integer == 44)
		dma.speed = 44100;
	if (s_khz->integer == 22)
		dma.speed = 22050;
	else
		dma.speed = 11025;

	memset (&format, 0, sizeof(format));
	format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = dma.channels;
    format.wBitsPerSample = dma.samplebits;
    format.nSamplesPerSec = dma.speed;
    format.nBlockAlign = format.nChannels * format.wBitsPerSample / 8;
    format.cbSize = 0;
    format.nAvgBytesPerSec = format.nSamplesPerSec*format.nBlockAlign;

	memset (&dsbuf, 0, sizeof(dsbuf));
	dsbuf.dwSize = sizeof(DSBUFFERDESC);
	// Micah: take advantage of 2D hardware.if available.
	dsbuf.dwFlags = DSBCAPS_CTRLFREQUENCY | DSBCAPS_LOCHARDWARE;
	dsbuf.dwBufferBytes = SECONDARY_BUFFER_SIZE;
	dsbuf.lpwfxFormat = &format;

	memset(&dsbcaps, 0, sizeof(dsbcaps));
	dsbcaps.dwSize = sizeof(dsbcaps);

	Com_DPrintf( "...creating secondary buffer: " );
	if (DS_OK == pDS->lpVtbl->CreateSoundBuffer(pDS, &dsbuf, &pDSBuf, NULL)) {
		Com_Printf( "locked hardware.  ok\n" );
	}
	else {
		// Couldn't get hardware, fallback to software.
		dsbuf.dwFlags = DSBCAPS_CTRLFREQUENCY | DSBCAPS_LOCSOFTWARE;
		if (DS_OK != pDS->lpVtbl->CreateSoundBuffer(pDS, &dsbuf, &pDSBuf, NULL)) {
			Com_Printf( "failed\n" );
			SNDDMA_Shutdown ();
			return 0;
		}
		Com_DPrintf( "forced to software.  ok\n" );
	}

	// Make sure mixer is active
	if ( DS_OK != pDSBuf->lpVtbl->Play(pDSBuf, 0, 0, DSBPLAY_LOOPING) ) {
		Com_Printf ("*** Looped sound play failed ***\n");
		SNDDMA_Shutdown ();
		return 0;
	}

	// get the returned buffer size
	if ( DS_OK != pDSBuf->lpVtbl->GetCaps (pDSBuf, &dsbcaps) ) {
		Com_Printf ("*** GetCaps failed ***\n");
		SNDDMA_Shutdown ();
		return 0;
	}

	gSndBufSize = dsbcaps.dwBufferBytes;

	dma.channels = format.nChannels;
	dma.samplebits = format.wBitsPerSample;
	dma.speed = format.nSamplesPerSec;
	dma.samples = gSndBufSize/(dma.samplebits/8);
	dma.submission_chunk = 1;
	dma.buffer = NULL;			// must be locked first

	sample16 = (dma.samplebits/8) - 1;

	return 1;
}

/*
=================
SNDDMA_Activate

When we change windows we need to do this
=================
*/
void SNDDMA_Activate( void ) {
	if ( !pDS ) {
		return;
	}

	if ( DS_OK != pDS->lpVtbl->SetCooperativeLevel( pDS, g_wv.hWnd, DSSCL_NORMAL ) )	{
		Com_Printf ("sound SetCooperativeLevel failed\n");
		SNDDMA_Shutdown ();
	}
}

qboolean S_MILES_Play_LoadedMP3( int loop ) {
	qboolean	result;

	result = qfalse;
	if ( s_mp3Buffer && s_mp3Sample ) {
		AIL_init_sample( s_mp3Sample );
		if ( !AIL_set_named_sample_file( s_mp3Sample, ".mp3", s_mp3Buffer, s_mp3Length, 0 ) ) {
			Com_Printf( "Could not setup mp3 file!" );
			return qfalse;
		}

		if ( loop == 1 ) {
			AIL_set_sample_loop_count( s_mp3Sample, 0 );
		} else {
			AIL_set_sample_loop_count( s_mp3Sample, 1 );
		}

		AIL_set_sample_volume( s_mp3Sample, S_MILES_GetMasterVolume() * 127.0 );
		AIL_start_sample( s_mp3Sample );
		Com_Printf( "Playing mp3\n" );
		result = qtrue;
	}

	return result;
}

void S_MILES_StartDialog( int entnum, int entchannel, sfx_t *sfx, float volume, float min_dist ) {
	int					i;
	int					chan;
	dialogChannel_t		*st = NULL;
	sfxinfo_t			*info;
	float				vol;

	if ( entchannel == CHAN_MENU ) {
		for ( i = 0; i < MAX_DIALOG_CHANNELS; i++ ) {
			if ( s_dialogChannels[ i ].entchannel == CHAN_MENU && AIL_sample_status( s_dialogChannels[ i ].handle ) == SMP_PLAYING ) {
				AIL_stop_sample( s_dialogChannels[ i ].handle );
			}
		}
	}

	chan = -1;
	for ( i = 0; i < MAX_DIALOG_CHANNELS; i++ ) {
		st = &s_dialogChannels[ i ];
		if ( AIL_sample_status( st->handle ) != SMP_PLAYING && st->state != 1 ) {
			chan = i;
			break;
		}
	}

	if ( chan == -1 ) {
		Com_DPrintf( "Could not find a free dialog channel\n" );
		return;
	}

	info = &sfx_infos[ sfx->info_index ];

	if ( st->entchannel == CHAN_MENU ) {
		vol = s_volume->value * info->volume;
		st->volume = info->volume;
	} else if ( volume < 0 ) {
		vol = S_MILES_GetMasterVolume() * info->volume;
		st->volume = info->volume;
	} else {
		vol = S_MILES_GetMasterVolume() * volume;
		st->volume = volume;
	}

	st->at_listener = ( info->localsound != 0 );
	if ( min_dist < 0 ) {
		st->min_dist = info->mindist;
	} else {
		st->min_dist = min_dist;
	}

	st->handle = s_dialogChannels[ chan ].handle;
	AIL_init_sample( st->handle );
	if ( !AIL_set_named_sample_file( st->handle, ".mp3", sfx->data, sfx->soundLength, 0 ) ) {
		Com_Printf( "Could not setup dialog file!" );
		return;
	}

	AIL_set_sample_volume( st->handle, vol * 127.0 );
	st->state = 1;
	st->entnum = entnum;
	st->entchannel = entchannel;
	if ( entchannel == CHAN_MENU ) {
		st->state = 2;
		AIL_start_sample( st->handle );
	}

	if ( s_show_sounds->integer > 0 ) {
		Com_DPrintf( "%d - %s (vol %f)\n", cl.serverTime, sfx->soundName, volume );
	}
}

void S_MILES_StartSound( vec3_t origin, int entnum, int entchannel, int sfxHandle, float volume, float min_dist ) {
	sfx_t				*sfx;
	sfxinfo_t			*info;
	milesChannel_t		*ch;
	H3DSAMPLE			handle;
	int					chan;
	float				dist;

	sfx = &s_knownSfx[ sfxHandle ];
	if ( !sfx || !sfx->data ) {
		return;
	}

	info = &sfx_infos[ sfx->info_index ];

	if ( strstr( sfx->soundName, ".mp3" ) ) {
		S_MILES_StartDialog( entnum, entchannel, sfx, volume, min_dist );
		return;
	}

	if ( !S_MILES_UnderInstanceLimit( sfx ) ) {
		return;
	}

	chan = S_MILES_PickChannel( entnum, entchannel );
	if ( chan == -1 ) {
		if ( developer && developer->integer ) {
			Com_DPrintf( "No free channel for %s\n", sfx->soundName );
			S_DumpInfo();
		}
		return;
	}

	ch = &s_milesChannels[ chan ];
	handle = ch->handle;
	ch->entchannel = entchannel;
	if ( AIL_3D_sample_status( handle ) == SMP_PLAYING ) {
		AIL_end_3D_sample( handle );
	}

	ch->state = 1;
	ch->thesfx = sfx;
	ch->looping = 0;
	ch->loop_block = 0;
	if ( info->localsound || min_dist == 30101.0 || entchannel == CHAN_MENU ) {
		ch->at_listener = 1;
	} else {
		ch->at_listener = 0;
	}
	ch->trace_time = 0;

	if ( !AIL_set_3D_sample_file( handle, sfx->data ) ) {
		Com_DPrintf( "Set sample error - %s\n", AIL_last_error() );
		ch->state = 0;
		return;
	}

	if ( min_dist < 0 ) {
		dist = info->mindist;
	} else {
		dist = min_dist;
	}

	ch->max_dist = dist * 64.0;
	AIL_set_3D_sample_distances( handle, ch->max_dist / 52.49, dist / 52.49 );

	if ( entchannel == CHAN_MENU ) {
		if ( volume < 0 ) {
			ch->master_vol = s_volume->value * info->volume;
		} else {
			ch->master_vol = volume * s_volume->value;
		}
	} else if ( volume < 0 ) {
		ch->master_vol = S_MILES_GetMasterVolume() * info->volume;
	} else {
		ch->master_vol = S_MILES_GetMasterVolume() * volume;
	}

	AIL_set_3D_sample_volume( handle, ch->master_vol * 127.0 );

	if ( ch->master_vol == 0 ) {
		ch->master_vol = 0.8f;
	}

	if ( s_show_sounds->integer > 0 ) {
		Com_DPrintf( "%d - %s (vol %f, mindist %f)\n", cl.serverTime, sfx->soundName, ch->master_vol, dist );
	}

	AIL_set_3D_velocity_vector( handle, 0, 0, 0 );

	if ( entnum != ENTITYNUM_NONE && entnum != -1 ) {
		ch->entnum = entnum;
		ch->fixed_origin = 0;
		if ( origin ) {
			ch->org_x = -origin[0];
			ch->org_y = origin[2];
			ch->org_z = -origin[1];
			ch->origin_time = cl.serverTime - 1;
			if ( ch->origin_time < 0 ) {
				ch->origin_time = 0;
			}
		} else {
			ch->origin_time = 0;
		}
	} else {
		ch->org_x = -origin[0];
		ch->org_y = origin[2];
		ch->org_z = -origin[1];
		AIL_set_3D_position( handle, ch->org_x / 52.49, ch->org_y / 52.49, ch->org_z / 52.49 );
		ch->fixed_origin = 1;
		ch->entnum = 0;
	}

	AIL_set_3D_sample_offset( handle, 0 );

	if ( info->loopstart != -1 ) {
		AIL_set_3D_sample_loop_block( handle, info->loopstart, info->loopend );
		AIL_set_3D_sample_loop_count( handle, 0 );
		ch->loop_block = 1;
		if ( s_show_sounds->integer > 0 ) {
			Com_DPrintf( "loopblock - %d to %d\n", info->loopstart, info->loopend );
		}
	} else {
		AIL_set_3D_sample_loop_count( handle, 1 );
	}

	if ( ch->entchannel == CHAN_MENU ) {
		ch->state = 2;
		AIL_start_3D_sample( ch->handle );
		ch->end_time = sfx->duration + cl.serverTime + 250.0;
	}
}

void	Music_Update( void );

void S_MILES_AddLoopSounds( void ) {
	milesLoopSound_t	*lp;
	milesLoopSound_t	*e;
	milesChannel_t		*ch;
	vec3_t				org;
	vec3_t				pos;
	vec3_t				dir;
	float				mindist;
	float				maxdist;
	float				basevol;
	float				sum;
	float				maxvol;
	float				dist;
	float				volume = 0;
	double				scale;
	float				limit;
	double				dtmp;
	int					multi;
	int					positive;
	int					i;
	int					j;
	int					chan;

	for ( i = 0; i < MAX_LOOP_SOUNDS; i++ ) {
		s_milesLoopSounds[ i ].merged = 0;
	}

	AIL_3D_position( s_milesProvider.listener, &org[ 0 ], &org[ 1 ], &org[ 2 ] );
	org[ 0 ] = org[ 0 ] * 52.49;
	org[ 1 ] = org[ 1 ] * 52.49;
	org[ 2 ] = 52.49 * org[ 2 ];

	for ( i = 0; i < MAX_LOOP_SOUNDS; i++ ) {
		lp = &s_milesLoopSounds[ i ];

		if ( lp->merged || !lp->sfx ) {
			continue;
		}

		if ( lp->min_dist == DEFAULT_MIN_DIST ) {
			mindist = sfx_infos[ lp->sfx->info_index ].mindist;
		} else {
			mindist = lp->min_dist;
		}

		maxdist = mindist * 64.0;

		if ( lp->base_volume == DEFAULT_VOL ) {
			dtmp = sfx_infos[ lp->sfx->info_index ].volume;
		} else {
			dtmp = lp->base_volume;
		}

		basevol = dtmp * s_ambient_volume_level;
		sum = 0.0;
		maxvol = 0.0;

		if ( lp->stationary ) {
			for ( j = 0; j < MAX_LOOP_SOUNDS; j++ ) {
				e = &s_milesLoopSounds[ j ];

				if ( e->sfx == lp->sfx ) {
					e->delta[ 0 ] = e->origin[ 0 ] - org[ 0 ];
					e->delta[ 1 ] = e->origin[ 1 ] - org[ 1 ];
					e->delta[ 2 ] = e->origin[ 2 ] - org[ 2 ];
					dist = VectorLength( e->delta );

					if ( dist <= mindist ) {
						e->volume = basevol;
					} else if ( maxdist <= dist ) {
						e->volume = 0.0;
					} else {
						e->volume = mindist * basevol / dist;
					}

					if ( e->volume > maxvol ) {
						maxvol = e->volume;
					}

					e->merged = 1;
					sum = e->volume + sum;
				}
			}
		} else {
			lp->delta[ 0 ] = lp->origin[ 0 ] - org[ 0 ];
			lp->delta[ 1 ] = lp->origin[ 1 ] - org[ 1 ];
			lp->delta[ 2 ] = lp->origin[ 2 ] - org[ 2 ];
			dist = VectorLength( lp->delta );

			if ( dist <= mindist ) {
				lp->volume = basevol;
			} else if ( maxdist <= dist ) {
				lp->volume = 0.0;
			} else {
				lp->volume = mindist * basevol / dist;
			}

			maxvol = lp->volume;
			sum = lp->volume;
		}

		limit = sfx_infos[ lp->sfx->info_index ].maxfactor;

		if ( limit >= 1.0 ) {
			dtmp = limit * maxvol;

			if ( sum > dtmp ) {
				sum = dtmp;
			}
		}

		positive = sum > 0.0;
		if ( positive ) {
			pos[ 2 ] = 0.0;
			pos[ 1 ] = 0.0;
			pos[ 0 ] = 0.0;

			multi = lp->stationary;
			if ( multi ) {
				for ( j = 0; j < MAX_LOOP_SOUNDS; j++ ) {
					e = &s_milesLoopSounds[ j ];

					if ( e->sfx == lp->sfx ) {
						VectorNormalize( e->delta );
						scale = e->volume / sum;
						e->delta[ 0 ] = e->delta[ 0 ] * scale;
						e->delta[ 1 ] = e->delta[ 1 ] * scale;
						e->delta[ 2 ] = scale * e->delta[ 2 ];
						pos[ 0 ] = e->delta[ 0 ] + pos[ 0 ];
						pos[ 1 ] = e->delta[ 1 ] + pos[ 1 ];
						pos[ 2 ] = e->delta[ 2 ] + pos[ 2 ];
					}
				}

				if ( sum > 1.0 ) {
					sum = 1.0;
				}

				volume = S_MILES_GetMasterVolume() * 127.0 * sum;
			} else {
				pos[ 0 ] = lp->origin[ 0 ];
				pos[ 1 ] = lp->origin[ 1 ];
				pos[ 2 ] = lp->origin[ 2 ];
				volume = S_MILES_GetMasterVolume() * 127.0;
			}

			if ( multi ) {
				VectorNormalize( pos );
				scale = mindist * 0.5;
				pos[ 0 ] = pos[ 0 ] * scale;
				pos[ 1 ] = pos[ 1 ] * scale;
				pos[ 2 ] = scale * pos[ 2 ];
				pos[ 0 ] = pos[ 0 ] + org[ 0 ];
				pos[ 1 ] = pos[ 1 ] + org[ 1 ];
				pos[ 2 ] = pos[ 2 ] + org[ 2 ];
			}
		} else {
			if ( lp->playing ) {
				if ( s_show_sounds->integer > 0 ) {
					Com_DPrintf( "%d - stopped loop - %s\n", cl.serverTime, s_milesChannels[ lp->channel ].thesfx->soundName );
				}

				ch = &s_milesChannels[ lp->channel ];
				AIL_end_3D_sample( ch->handle );
				ch->thesfx = 0;
				lp->playing = 0;

				if ( lp->stationary ) {
					for ( j = 0; j < MAX_LOOP_SOUNDS; j++ ) {
						e = &s_milesLoopSounds[ j ];
						if ( e->sfx == lp->sfx ) {
							e->playing = 0;
						}
					}
				}
			}
		}

		if ( positive ) {
			if ( !lp->playing ) {
				if ( s_show_sounds->integer > 0 ) {
					Com_DPrintf( "%d - started loop - %s\n", cl.serverTime, lp->sfx->soundName );
				}

				chan = S_MILES_PickChannel( 0, 0 );

				if ( chan == -1 ) {
					if ( developer && developer->integer ) {
						Com_DPrintf( "No free loop channel for %s\n", lp->sfx->soundName );
						S_DumpInfo();
					}

					continue;
				}

				ch = &s_milesChannels[ chan ];
				ch->entnum = 0;
				ch->entchannel = 0;

				if ( AIL_3D_sample_status( ch->handle ) == SMP_PLAYING ) {
					AIL_end_3D_sample( ch->handle );
				}

				if ( !AIL_set_3D_sample_file( ch->handle, lp->sfx->data ) ) {
					Com_DPrintf( "Set sample error - %s\n", AIL_last_error() );
					return;
				}

				AIL_set_3D_sample_distances( ch->handle, maxdist / 52.49, mindist / 52.49 );
				AIL_set_3D_position( ch->handle, pos[ 0 ] / 52.49, pos[ 1 ] / 52.49, pos[ 2 ] / 52.49 );
				AIL_set_3D_velocity_vector( ch->handle, lp->velocity[ 0 ] / 52.49, lp->velocity[ 1 ] / 52.49, lp->velocity[ 2 ] / 52.49 );
				ch->thesfx = lp->sfx;
				ch->fixed_origin = 1;
				ch->looping = 1;
				dir[ 0 ] = org[ 0 ] - pos[ 0 ];
				dir[ 1 ] = org[ 1 ] - pos[ 1 ];
				dir[ 2 ] = org[ 2 ] - pos[ 2 ];
				AIL_set_3D_orientation( ch->handle, dir[ 0 ], dir[ 1 ], dir[ 2 ], 0.0, 1.0, 0.0 );
				AIL_set_3D_sample_offset( ch->handle, ( cls.realtime - lp->start_time ) * ( dma.samplebits / 8 ) * dma.speed / 1000 % lp->sfx->soundLength );
				AIL_set_3D_sample_loop_count( ch->handle, 0 );
				ch->master_vol = volume / 127.0;
				AIL_set_3D_sample_volume( ch->handle, ( int )volume );
				AIL_start_3D_sample( ch->handle );
				S_MILES_SetChannelReverb( chan, s_reverbRoomType, s_reverbLevel );
				lp->playing = 1;
				lp->channel = chan;

				if ( lp->stationary ) {
					for ( j = 0; j < MAX_LOOP_SOUNDS; j++ ) {
						if ( s_milesLoopSounds[ j ].sfx == lp->sfx ) {
							s_milesLoopSounds[ j ].playing = 1;
							s_milesLoopSounds[ j ].channel = chan;
						}
					}
				}
			} else {
				ch = &s_milesChannels[ lp->channel ];

				if ( ch->thesfx != lp->sfx ) {
					lp->playing = 0;
				} else {
					AIL_set_3D_position( ch->handle, pos[ 0 ] / 52.49, pos[ 1 ] / 52.49, pos[ 2 ] / 52.49 );
					ch->master_vol = volume / 127.0;
					AIL_set_3D_sample_volume( ch->handle, ( int )volume );

					if ( s_reverbApplied ) {
						S_MILES_SetChannelReverb( lp->channel, s_reverbRoomType, s_reverbLevel );
					}

					AIL_set_3D_sample_distances( ch->handle, maxdist / 52.49, mindist / 52.49 );
				}
			}
		}
	}
}

void S_MILES_Respatialize( int entityNum, vec3_t origin, vec3_t axis[3] ) {
	milesChannel_t		*ch;
	dialogChannel_t		*s;
	vec3_t				lpos;
	vec3_t				sndpos;
	vec3_t				entorg;
	vec3_t				dir;
	vec3_t				up;
	vec3_t				tmp;
	vec3_t				entvel;
	vec3_t				vel;
	vec3_t				start;
	vec3_t				end;
	trace_t				tr;
	float				vol;
	float				dist;
	int					i;
	int					pan;

	if ( cls.takingScreenshot ) {
		return;
	}

	listener_number = entityNum;
	lpos[ 0 ] = -origin[ 0 ];
	lpos[ 1 ] = origin[ 2 ];
	lpos[ 2 ] = -origin[ 1 ];
	AIL_set_3D_position( s_milesProvider.listener, lpos[ 0 ] / 52.49, lpos[ 1 ] / 52.49, lpos[ 2 ] / 52.49 );
	AIL_set_3D_velocity_vector( s_milesProvider.listener, 0.0, 0.0, 0.0 );
	AIL_set_3D_orientation( s_milesProvider.listener, -axis[ 0 ][ 0 ], axis[ 2 ][ 0 ], -axis[ 1 ][ 0 ], -axis[ 0 ][ 2 ], axis[ 2 ][ 2 ], -axis[ 1 ][ 2 ] );

	if ( s_milesExtraProvider.handle ) {
		AIL_set_3D_position( s_milesExtraProvider.listener, lpos[ 0 ] / 52.49, lpos[ 1 ] / 52.49, lpos[ 2 ] / 52.49 );
		AIL_set_3D_velocity_vector( s_milesExtraProvider.listener, 0.0, 0.0, 0.0 );
		AIL_set_3D_orientation( s_milesExtraProvider.listener, -axis[ 0 ][ 0 ], axis[ 2 ][ 0 ], -axis[ 1 ][ 0 ], -axis[ 0 ][ 2 ], axis[ 2 ][ 2 ], -axis[ 1 ][ 2 ] );
	}

	for ( i = 0; i < MAX_MILES_CHANNELS; i++ ) {
		ch = &s_milesChannels[ i ];

		if ( !ch->looping && !ch->loop_block && ch->end_time < cl.serverTime && AIL_3D_sample_status( ch->handle ) == SMP_PLAYING ) {
			AIL_end_3D_sample( ch->handle );
			continue;
		}

		if ( ( AIL_3D_sample_status( ch->handle ) == SMP_PLAYING || ch->state == 1 ) && !ch->looping ) {
			if ( !ch->fixed_origin ) {
				if ( ch->at_listener ) {
					sndpos[ 0 ] = lpos[ 0 ];
					sndpos[ 1 ] = lpos[ 1 ];
					sndpos[ 2 ] = lpos[ 2 ];
					AIL_set_3D_position( ch->handle, lpos[ 0 ] / 52.49, lpos[ 1 ] / 52.49, lpos[ 2 ] / 52.49 );
				} else {
					if ( s_entities[ ch->entnum ].update_time > ch->origin_time ) {
						entorg[ 0 ] = s_entities[ ch->entnum ].origin[ 0 ];
						entorg[ 1 ] = s_entities[ ch->entnum ].origin[ 1 ];
						entorg[ 2 ] = s_entities[ ch->entnum ].origin[ 2 ];
						sndpos[ 0 ] = -entorg[ 0 ];
						sndpos[ 1 ] = entorg[ 2 ];
						sndpos[ 2 ] = -entorg[ 1 ];
						ch->org_x = sndpos[ 0 ];
						ch->org_y = sndpos[ 1 ];
						ch->org_z = sndpos[ 2 ];
						ch->origin_time = s_entities[ ch->entnum ].update_time;
					} else {
						sndpos[ 0 ] = ( ch->org_x );
						sndpos[ 1 ] = ch->org_y;
						sndpos[ 2 ] = ch->org_z;

						if ( ch->loop_block ) {
							AIL_end_3D_sample( ch->handle );
							ch->state = 0;
							continue;
						}
					}

					if ( s_entities[ ch->entnum ].use_listener ) {
						sndpos[ 0 ] = lpos[ 0 ];
						sndpos[ 1 ] = lpos[ 1 ];
						sndpos[ 2 ] = lpos[ 2 ];
					}

					if ( ch->entnum == listener_number && sndpos[ 0 ] == lpos[ 0 ] && sndpos[ 2 ] == lpos[ 2 ] ) {
						if ( lpos[ 1 ] - sndpos[ 1 ] > 89.9 && lpos[ 1 ] - sndpos[ 1 ] < 90.1 ) {
							sndpos[ 0 ] = lpos[ 0 ];
							sndpos[ 1 ] = lpos[ 1 ];
							sndpos[ 2 ] = lpos[ 2 ];
						}
					}

					AIL_set_3D_position( ch->handle, sndpos[ 0 ] / 52.49, sndpos[ 1 ] / 52.49, sndpos[ 2 ] / 52.49 );
					entvel[ 0 ] = s_entities[ ch->entnum ].velocity[ 0 ];
					entvel[ 1 ] = s_entities[ ch->entnum ].velocity[ 1 ];
					entvel[ 2 ] = s_entities[ ch->entnum ].velocity[ 2 ];
					vel[ 0 ] = -entvel[ 0 ] / 52.49 / 500.0;
					vel[ 1 ] = entvel[ 2 ] / 52.49 / 500.0;
					vel[ 2 ] = -entvel[ 1 ] / 52.49 / 500.0;
					AIL_set_3D_velocity_vector( ch->handle, vel[ 0 ] / 52.49, vel[ 1 ] / 52.49, vel[ 2 ] / 52.49 );
				}
			} else {
				sndpos[ 0 ] = ch->org_x;
				sndpos[ 1 ] = ch->org_y;
				sndpos[ 2 ] = ch->org_z;
			}

			dir[ 0 ] = lpos[ 0 ] - sndpos[ 0 ];
			dir[ 1 ] = lpos[ 1 ] - sndpos[ 1 ];
			dir[ 2 ] = lpos[ 2 ] - sndpos[ 2 ];

			if ( dir[ 0 ] == 0.0 && dir[ 1 ] == 0.0 && dir[ 2 ] == 0.0 ) {
				dir[ 0 ] = axis[ 0 ][ 0 ];
				dir[ 1 ] = axis[ 2 ][ 0 ];
				dir[ 2 ] = ( axis[ 1 ][ 0 ] );
			}

			PerpendicularVector( up, dir );
			AIL_set_3D_orientation( ch->handle, dir[ 0 ], dir[ 1 ], dir[ 2 ], up[ 0 ], up[ 1 ], up[ 2 ] );

			if ( ch->trace_time < cl.serverTime / 1000 ) {
				end[ 0 ] = -sndpos[ 0 ];
				end[ 1 ] = -sndpos[ 2 ];
				end[ 2 ] = sndpos[ 1 ];
				start[ 0 ] = -lpos[ 0 ];
				start[ 1 ] = -lpos[ 2 ];
				start[ 2 ] = lpos[ 1 ];
				CM_BoxTrace( &tr, end, start, NULL, NULL, 0, CONTENTS_SOLID, qfalse );

				if ( tr.fraction < 1.0 && tr.entityNum != listener_number ) {
					AIL_set_3D_sample_obstruction( ch->handle, 0.5 );
				}

				ch->trace_time = cl.serverTime / 1000 + 0.5;
			}

			if ( s_reverbApplied ) {
				S_MILES_SetChannelReverb( i, s_reverbRoomType, s_reverbLevel );
			}

			if ( ch->state == 1 ) {
				if ( S_MILES_WithinQuarterDistance( sndpos, lpos, ch->max_dist ) ) {
					if ( !s_reverbApplied ) {
						S_MILES_SetChannelReverb( i, s_reverbRoomType, s_reverbLevel );
					}

					AIL_start_3D_sample( ch->handle );
					ch->state = 2;
					ch->end_time = ( int )ch->thesfx->duration + cl.serverTime + 250;

					if ( s_show_sounds_really_playing->integer ) {
						tmp[ 0 ] = sndpos[ 0 ] - lpos[ 0 ];
						tmp[ 1 ] = sndpos[ 1 ] - lpos[ 1 ];
						tmp[ 2 ] = sndpos[ 2 ] - lpos[ 2 ];
						dist = ( VectorLength( tmp ) );
						Com_DPrintf( "%d - %s (%0.f / %.0f)\n", cl.serverTime, ch->thesfx->soundName, dist, ch->max_dist * 0.25 );
					}
				} else {
					ch->state = 0;
					AIL_end_3D_sample( ch->handle );
				}
			}
		}
	}

	for ( i = 0; i < MAX_DIALOG_CHANNELS; i++ ) {
		s = &s_dialogChannels[ i ];

		if ( s->state == 1 || AIL_sample_status( s->handle ) == SMP_PLAYING ) {
			entorg[ 0 ] = s_entities[ s->entnum ].origin[ 0 ];
			entorg[ 1 ] = s_entities[ s->entnum ].origin[ 1 ];
			entorg[ 2 ] = s_entities[ s->entnum ].origin[ 2 ];
			tmp[ 0 ] = -axis[ 0 ][ 1 ];
			tmp[ 1 ] = axis[ 2 ][ 1 ];
			tmp[ 2 ] = -axis[ 1 ][ 1 ];
			sndpos[ 0 ] = -entorg[ 0 ];
			sndpos[ 1 ] = entorg[ 2 ];
			sndpos[ 2 ] = -entorg[ 1 ];

			pan = s->at_listener ? 64 : S_MILES_SpatializePan( lpos, tmp, sndpos );
			AIL_set_sample_pan( s->handle, pan );
			vol = S_MILES_GetMasterVolume() * s->volume;

			vol = s->at_listener ? vol : ( dir[ 0 ] = lpos[ 0 ] - sndpos[ 0 ], dir[ 1 ] = lpos[ 1 ] - sndpos[ 1 ], dir[ 2 ] = lpos[ 2 ] - sndpos[ 2 ], dist = VectorLength( dir ), dist <= s->min_dist ? vol : vol * s->min_dist / dist );

			AIL_set_sample_volume( s->handle, ( int )( vol * 127.0 ) );

			if ( s->state == 1 ) {
				s->state = 2;
				AIL_start_sample( s->handle );
			}
		}
	}

	S_MILES_AddLoopSounds();
	s_reverbApplied = 0;
}

void S_MILES_Update( void ) {
	int					i;
	int					j;
	int					count;
	qboolean			found;
	milesChannel_t		*slots;
	float				vol;

	slots = s_milesChannels;

	if ( cl.snap.ps.stats[ STAT_CINEMATIC ] ) {
		S_SetGlobalAmbientVolumeLevel( 0.5f );
	} else {
		S_SetGlobalAmbientVolumeLevel( 1.0f );
	}

	if ( paused->integer && !s_soundPaused ) {
		S_MILES_PauseSounds();
	}

	if ( !paused->integer && s_soundPaused ) {
		S_MILES_ResumeSounds();
	}

	if ( fading ) {
		s_fadeVolume = 1.0 - ( cls.realtime - s_fadeStartTime ) / ( s_fadeEndTime - s_fadeStartTime );
		if ( s_fadeVolume < 0 ) {
			s_fadeVolume = 0;
		}
		music_volume_changed = 1;
	}

	if ( s_volume->modified ) {
		s_volume->modified = qfalse;
		music_volume_changed = 1;

		if ( s_lastMasterVolume ) {
			for ( i = 0; i < MAX_MILES_CHANNELS; i++ ) {
				if ( AIL_3D_sample_status( slots[ i ].handle ) == SMP_PLAYING || slots[ i ].state == 1 || slots[ i ].state == 3 ) {
					vol = S_MILES_GetMasterVolume() / s_lastMasterVolume * slots[ i ].master_vol;
					slots[ i ].master_vol = vol;
					AIL_set_3D_sample_volume( slots[ i ].handle, vol * 127.0 );
				}
			}
		}

		s_lastMasterVolume = S_MILES_GetMasterVolume();
	}

	if ( s_speaker_type->modified ) {
		s_speaker_type->modified = qfalse;
		AIL_set_3D_speaker_type( s_milesProvider.handle, s_speaker_type->integer );
		if ( s_milesExtraProvider.handle ) {
			AIL_set_3D_speaker_type( s_milesExtraProvider.handle, s_speaker_type->integer );
		}
	}

	if ( s_reverb->modified ) {
		s_reverb->modified = qfalse;
		s_reverbEnabled = ( s_reverb->integer == 1 );
	}

	if ( s_show_cpu->integer == 1 ) {
		Com_DPrintf( "CPU %% = %u\n", AIL_digital_CPU_percent( s_milesDigitalDriver ) );
	}

	if ( s_show_num_active_sounds->integer == 1 ) {
		count = 0;
		for ( i = 0; i < MAX_MILES_CHANNELS; i++ ) {
			if ( AIL_3D_sample_status( slots[ i ].handle ) == SMP_PLAYING ) {
				count++;
			}
		}
		Com_DPrintf( "Number of active sounds = %d\n", count );
	}

	Music_Update();

	for ( i = 0; i < MAX_LOOP_SOUNDS; i++ ) {
		if ( !s_milesLoopSounds[ i ].active && s_milesLoopSounds[ i ].playing ) {
			found = qfalse;
			if ( s_milesLoopSounds[ i ].stationary ) {
				for ( j = 0; j < MAX_LOOP_SOUNDS; j++ ) {
					if ( s_milesLoopSounds[ j ].sfx == s_milesLoopSounds[ i ].sfx && s_milesLoopSounds[ j ].active ) {
						found = qtrue;
						break;
					}
				}
			}

			if ( !found && s_milesLoopSounds[ i ].sfx == slots[ s_milesLoopSounds[ i ].channel ].thesfx ) {
				if ( s_show_sounds->integer > 0 ) {
					Com_DPrintf( "%d - stopped loop - %s\n", cl.serverTime, slots[ s_milesLoopSounds[ i ].channel ].thesfx->soundName );
				}
				AIL_end_3D_sample( slots[ s_milesLoopSounds[ i ].channel ].handle );
				slots[ s_milesLoopSounds[ i ].channel ].thesfx = NULL;
				slots[ s_milesLoopSounds[ i ].channel ].state = 0;
			}

			s_milesLoopSounds[ i ].sfx = NULL;
			s_milesLoopSounds[ i ].playing = 0;

			if ( s_milesLoopSounds[ i ].stationary ) {
				for ( j = 0; j < MAX_LOOP_SOUNDS; j++ ) {
					if ( s_milesLoopSounds[ j ].sfx == s_milesLoopSounds[ i ].sfx ) {
						s_milesLoopSounds[ j ].playing = 0;
					}
				}
			}
		}
	}
}

void setup_MILES_sound_interface( void ) {
	S_real_StartSound = S_MILES_StartSound;
	S_real_ClearLoopingSounds = S_MILES_ClearLoopingSounds;
	S_real_AddLoopingSound = S_MILES_AddLoopingSound;
	S_real_Respatialize = S_MILES_Respatialize;
	S_real_StopAllSounds = S_MILES_StopAllSounds;
	S_real_Update = S_MILES_Update;
	S_real_StopSound = S_MILES_StopSound;
	S_real_SetReverb = S_MILES_SetReverb;
}

void MUSIC_PlaySong_f( void ) {
	if ( Cmd_Argc() != 2 ) {
		Com_Printf( "playsong <song alias>\n" );
		return;
	}

	MUSIC_PlaySong( Cmd_Argv( 1 ) );
}

void	load_sfx_info( void );

/*
==================
SNDDMA_Init

Initialize direct sound
Returns false if failed
==================
*/
qboolean SNDDMA_Init(void) {
	int					i;
	HPROVIDER			provider;


	if ( USE_MILES && !S_MILES_LoadLibrary() ) {
		Com_Printf( "Could not load mss32.dll - could not start sound system\n" );
		return qfalse;
	}

	if ( USE_MILES ) {
		setup_MILES_sound_interface();

		s_milesdriver = Cvar_Get( "s_milesdriver", "software", CVAR_ARCHIVE | CVAR_SOUND_LATCH );
		s_reverb = Cvar_Get( "s_reverb", "0", CVAR_ARCHIVE | CVAR_SOUND_LATCH );
		s_show_cpu = Cvar_Get( "s_show_cpu", "0", 0 );
		s_show_num_active_sounds = Cvar_Get( "s_show_num_active_sounds", "0", 0 );
		s_show_sounds = Cvar_Get( "s_show_sounds", "0", 0 );
		s_show_sounds_really_playing = Cvar_Get( "s_show_sounds_really_playing", "0", 0 );
		s_speaker_type = Cvar_Get( "s_speaker_type", "0", CVAR_ARCHIVE );
		s_reverbEnabled = ( s_reverb->integer == 1 );

		AIL_startup();

		s_milesDigitalDriver = S_MILES_OpenDigitalDriver();
		if ( !s_milesDigitalDriver ) {
			Com_Printf( "Could not open a sound driver\n" );
			return qfalse;
		}

		s_lastMasterVolume = s_volume->value;

		S_MILES_Select3DProvider( s_milesdriver->string, &s_milesProvider );
		if ( !s_milesProvider.handle ) {
			Com_Printf( "Could not open primary 3D sound provider\n" );
			return qfalse;
		}

		AIL_3D_provider_attribute( s_milesProvider.handle, "Maximum supported samples", &s_milesProvider.max_samples );
		AIL_set_3D_speaker_type( s_milesProvider.handle, s_speaker_type->integer );

		s_milesExtraProvider.handle = 0;
		if ( s_milesProvider.max_samples < MAX_MILES_CHANNELS ) {
			S_MILES_Select3DProvider( "software", &s_milesExtraProvider );
			if ( !s_milesExtraProvider.handle ) {
				Com_Printf( "Could not open secondary 3D sound provider\n" );
				return qfalse;
			}

			AIL_3D_provider_attribute( s_milesExtraProvider.handle, "Maximum supported samples", &s_milesExtraProvider.max_samples );
			AIL_set_3D_speaker_type( s_milesExtraProvider.handle, s_speaker_type->integer );
		}

		for ( i = 0; i < MAX_MILES_CHANNELS; i++ ) {
			provider = s_milesProvider.handle;
			if ( i >= s_milesProvider.max_samples ) {
				provider = s_milesExtraProvider.handle;
			}

			if ( provider ) {
				s_milesChannels[ i ].handle = AIL_allocate_3D_sample_handle( provider );
			}

			if ( !s_milesChannels[ i ].handle ) {
				Com_Printf( "Failed to allocate sound handle %d\n", i );
			}
		}

		s_milesProvider.listener = AIL_open_3D_listener( s_milesProvider.handle );
		if ( s_milesExtraProvider.handle ) {
			s_milesExtraProvider.listener = AIL_open_3D_listener( s_milesExtraProvider.handle );
		}

		S_MILES_SetReverb( s_reverbRoomType, s_reverbLevel );

		s_mp3Sample = AIL_allocate_sample_handle( s_milesDigitalDriver );
		if ( !s_mp3Sample ) {
			Com_DPrintf( "Failed to allocate mp3 handle\n" );
		}

		for ( i = 0; i < 2; i++ ) {
			s_musicChannels[ i ].handle = AIL_allocate_sample_handle( s_milesDigitalDriver );
			if ( !s_musicChannels[ i ].handle ) {
				Com_Printf( "Failed to allocate music handle %d\n", i );
			}
		}

		for ( i = 0; i < MAX_DIALOG_CHANNELS; i++ ) {
			s_dialogChannels[ i ].handle = AIL_allocate_sample_handle( s_milesDigitalDriver );
			s_dialogChannels[ i ].state = 0;
			if ( !s_dialogChannels[ i ].handle ) {
				Com_Printf( "Failed to allocate dialog handle %d\n", i );
			}
		}

		Cmd_AddCommand( "playmp3", S_PlayMP3_f );
		Cmd_AddCommand( "stopmp3", S_StopMP3_f );
		Cmd_AddCommand( "loadsoundtrack", MUSIC_LoadSoundtrack_f );
		Cmd_AddCommand( "playsong", MUSIC_PlaySong_f );

		s_defaultMinDistance = 20.0f;
		s_defaultMaxDistance = 200.0f;
		s_defaultConeAngle = 180.0f;

		S_MILES_ClearLoopingSounds();
		load_sfx_info();

		return qtrue;
	}

	setup_QUAKE_sound_interface();

	memset ((void *)&dma, 0, sizeof (dma));
	dsound_init = 0;

	if ( SNDDMA_InitDS() ) {
		dsound_init = qtrue;

		Com_DPrintf( "Completed successfully\n" );
		return qtrue;
	}

	return qfalse;
}
