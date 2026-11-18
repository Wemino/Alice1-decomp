/*****************************************************************************
 * name:		cl_cin.c
 *
 * desc:		video and cinematic playback
 *
 * $Archive: /MissionPack/code/client/cl_cin.c $
 *
 * cl_glconfig.hwtype trtypes 3dfx/ragepro need 256x256
 *
 *****************************************************************************/

#include "q_shared.h"
#include "client.h"
#include "cdapfn.h"

#define MAXSIZE				8
#define MINSIZE				4

#define FMV_IDLE			0
#define FMV_PLAY			1
#define FMV_EOF				2

#define DEFAULT_CIN_WIDTH	512
#define DEFAULT_CIN_HEIGHT	256

#define ROQ_QUAD			0x1000
#define ROQ_QUAD_INFO		0x1001
#define ROQ_CODEBOOK		0x1002
#define ROQ_QUAD_VQ			0x1011
#define ROQ_QUAD_JPEG		0x1012
#define ROQ_QUAD_HANG		0x1013
#define ROQ_PACKET			0x1030
#define ZA_SOUND_MONO		0x1020
#define ZA_SOUND_STEREO		0x1021

extern glconfig_t glConfig;

typedef struct {
	int					status;
	byte				file[65536 + 8];
	byte				*buf;
	int					startTime;
	long				tfps;
	long				RoQPlayed;
	long				ROQSize;
	unsigned int		RoQFrameSize;
	fileHandle_t		iFile;
	long				mcomp[256];
	unsigned short		vq2[256 * 16 * 4];
	unsigned short		vq4[256 * 64 * 4];
	unsigned short		vq8[256 * 256 * 4];
	long				ROQ_YY_tab[256];
	long				ROQ_UB_tab[256];
	long				ROQ_UG_tab[256];
	long				ROQ_VG_tab[256];
	long				ROQ_VR_tab[256];
	byte				spare[12];
	long				samplesPerPixel;
	long				samplesPerLine;
	byte				*gray;
	long				screenDelta;
	long				xsize;
	long				ysize;
	long				maxsize;
	long				minsize;
	int					setIntroStage;
	int					introStage;
	qboolean			half;
	qboolean			interlaced;
	qboolean			smootheddouble;
	qboolean			inMemory;
	qboolean			holdAtEnd;
	byte				linbuf[DEFAULT_CIN_WIDTH * DEFAULT_CIN_HEIGHT * 4 * 2];
	byte				buf2[256 * 256 * 4];
	byte				*qStatus[2][16384];
	long				onQuad;
	long				reserved;
	long				xOff;
	long				yOff;
	long				normalBuffer0;
	short				sbuf[65536];
	unsigned int		roq_id;
	long				roq_flags;
	long				roqF0;
	long				roqF1;
	long				t[2];
	long				numQuads;
	long				roqFPS;
	short				sqrTable[256];
	void ( *VQ0 )( byte **status, unsigned char *qdata );
	void ( *VQ1 )( byte **status, unsigned char *qdata );
	void ( *VQNormal )( byte **status, unsigned char *qdata );
	void ( *VQBuffer )( byte **status, unsigned char *qdata );
} cinematics_t;

cinematics_t *cin;

//-----------------------------------------------------------------------------
// RllSetupTable
//
// Allocates and initializes the square table.
//
// Parameters:	None
//
// Returns:		Nothing
//-----------------------------------------------------------------------------
static void RllSetupTable( void ) {
	int z;

	for ( z = 0; z < 128; z++ ) {
		cin->sqrTable[z] = (short)( z * z );
		cin->sqrTable[z + 128] = (short)( -cin->sqrTable[z] );
	}
}

//-----------------------------------------------------------------------------
// RllDecodeMonoToMono
//
// Decode mono source data into a mono buffer.
//
// Parameters:	from -> buffer holding encoded data
//				to ->	buffer to hold decoded data
//				size =	number of bytes of input (= # of shorts of output)
//				signedOutput = 0 for unsigned output, non-zero for signed output
//				flag = flags from asset header
//
// Returns:		Number of samples placed in output buffer
//-----------------------------------------------------------------------------
long RllDecodeMonoToMono( unsigned char *from, short *to, unsigned int size, char signedOutput, unsigned short flag ) {
	unsigned int z;
	int prev;

	if ( signedOutput )
		prev = flag - 0x8000;
	else
		prev = flag;

	for ( z = 0; z < size; z++ ) {
		prev = to[z] = (short)( prev + cin->sqrTable[from[z]] );
	}
	return size; //*sizeof(short));
}

//-----------------------------------------------------------------------------
// RllDecodeMonoToStereo
//
// Decode mono source data into a stereo buffer. Output is 4 times the number
// of bytes in the input.
//
// Parameters:	from -> buffer holding encoded data
//				to ->	buffer to hold decoded data
//				size =	number of bytes of input (= 1/4 # of bytes of output)
//				signedOutput = 0 for unsigned output, non-zero for signed output
//				flag = flags from asset header
//
// Returns:		Number of samples placed in output buffer
//-----------------------------------------------------------------------------
long RllDecodeMonoToStereo( unsigned char *from, short *to, unsigned int size, char signedOutput, unsigned short flag ) {
	unsigned int z;
	int prev;

	if ( signedOutput )
		prev = flag - 0x8000;
	else
		prev = flag;

	for ( z = 0; z < size; z++ ) {
		prev = to[z * 2 + 0] = to[z * 2 + 1] = (short)( prev + cin->sqrTable[from[z]] );
	}

	return size; // * 2 * sizeof(short));
}

//-----------------------------------------------------------------------------
// RllDecodeStereoToStereo
//
// Decode stereo source data into a stereo buffer.
//
// Parameters:	from -> buffer holding encoded data
//				to ->	buffer to hold decoded data
//				size =	number of bytes of input (= 1/2 # of bytes of output)
//				signedOutput = 0 for unsigned output, non-zero for signed output
//				flag = flags from asset header
//
// Returns:		Number of samples placed in output buffer
//-----------------------------------------------------------------------------
long RllDecodeStereoToStereo( unsigned char *from, short *to, unsigned int size, char signedOutput, unsigned short flag ) {
	unsigned int z;
	unsigned char *zz = from;
	int	prevL, prevR;

	if ( signedOutput ) {
		prevL = ( flag & 0xff00 ) - 0x8000;
		prevR = ( ( flag & 0x00ff ) << 8 ) - 0x8000;
	} else {
		prevL = flag & 0xff00;
		prevR = ( flag & 0x00ff ) << 8;
	}

	for ( z = 0; z < size; z += 2 ) {
		prevL = to[z + 0] = (short)( prevL + cin->sqrTable[*zz++] );
		prevR = to[z + 1] = (short)( prevR + cin->sqrTable[*zz++] );
	}

	return ( size >> 1 ); //*sizeof(short));
}

//-----------------------------------------------------------------------------
// RllDecodeStereoToMono
//
// Decode stereo source data into a mono buffer.
//
// Parameters:	from -> buffer holding encoded data
//				to ->	buffer to hold decoded data
//				size =	number of bytes of input (= # of bytes of output)
//				signedOutput = 0 for unsigned output, non-zero for signed output
//				flag = flags from asset header
//
// Returns:		Number of samples placed in output buffer
//-----------------------------------------------------------------------------
long RllDecodeStereoToMono( unsigned char *from, short *to, unsigned int size, char signedOutput, unsigned short flag ) {
	unsigned int z;
	int prevL, prevR;

	if ( signedOutput ) {
		prevL = ( flag & 0xff00 ) - 0x8000;
		prevR = ( ( flag & 0x00ff ) << 8 ) - 0x8000;
	} else {
		prevL = flag & 0xff00;
		prevR = ( flag & 0x00ff ) << 8;
	}

	for ( z = 0; z < size; z += 1 ) {
		prevL = prevL + cin->sqrTable[from[z * 2]];
		prevR = prevR + cin->sqrTable[from[z * 2 + 1]];
		to[z] = (short)( ( prevL + prevR ) / 2 );
	}

	return size;
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void move8_32( byte *src, byte *dst, int spl ) {
	double *dsrc, *ddst;
	int dspl;

	dsrc = (double *)src;
	ddst = (double *)dst;
	dspl = spl >> 3;

	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += dspl; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += dspl; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += dspl; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += dspl; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += dspl; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += dspl; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += dspl; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void move4_32( byte *src, byte *dst, int spl ) {
	double *dsrc, *ddst;
	int dspl;

	dsrc = (double *)src;
	ddst = (double *)dst;
	dspl = spl >> 3;

	ddst[0] = dsrc[0]; ddst[1] = dsrc[1];
	dsrc += dspl; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1];
	dsrc += dspl; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1];
	dsrc += dspl; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1];
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void blit8_32( byte *src, byte *dst, int spl ) {
	double *dsrc, *ddst;
	int dspl;

	dsrc = (double *)src;
	ddst = (double *)dst;
	dspl = spl >> 3;

	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += 4; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += 4; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += 4; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += 4; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += 4; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += 4; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
	dsrc += 4; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1]; ddst[2] = dsrc[2]; ddst[3] = dsrc[3];
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/
#define movs double
static void blit4_32( byte *src, byte *dst, int spl ) {
	movs *dsrc, *ddst;
	int dspl;

	dsrc = (movs *)src;
	ddst = (movs *)dst;
	dspl = spl >> 3;

	ddst[0] = dsrc[0]; ddst[1] = dsrc[1];
	dsrc += 2; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1];
	dsrc += 2; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1];
	dsrc += 2; ddst += dspl;
	ddst[0] = dsrc[0]; ddst[1] = dsrc[1];
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void blit2_32( byte *src, byte *dst, int spl ) {
	double *dsrc, *ddst;
	int dspl;

	dsrc = (double *)src;
	ddst = (double *)dst;
	dspl = spl >> 3;

	ddst[0] = dsrc[0];
	ddst[dspl] = dsrc[1];
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void blitVQQuad32fs( byte **status, unsigned char *data ) {
	unsigned short	newd, celdata, code;
	unsigned int	index, i;

	newd = 0;
	celdata = 0;
	index = 0;

	do {
		if ( !newd ) {
			newd = 7;
			celdata = data[0] + data[1] * 256;
			data += 2;
		} else {
			newd--;
		}

		code = (unsigned short)( celdata & 0xc000 );
		celdata <<= 2;

		switch ( code ) {
		case 0x8000: // vq code
			blit8_32( (byte *)&cin->vq8[( *data ) * 128], status[index], cin->samplesPerLine );
			data++;
			index += 5;
			break;
		case 0xc000: // drop
			index++; // skip 8x8
			for ( i = 0; i < 4; i++ ) {
				if ( !newd ) {
					newd = 7;
					celdata = data[0] + data[1] * 256;
					data += 2;
				} else {
					newd--;
				}

				code = (unsigned short)( celdata & 0xc000 );
				celdata <<= 2;

				switch ( code ) { // code in top two bits of code
				case 0x8000:      // 4x4 vq code
					blit4_32( (byte *)&cin->vq4[( *data ) * 32], status[index], cin->samplesPerLine );
					data++;
					break;
				case 0xc000: // 2x2 vq code
					blit2_32( (byte *)&cin->vq2[( *data ) * 8], status[index], cin->samplesPerLine );
					data++;
					blit2_32( (byte *)&cin->vq2[( *data ) * 8], status[index] + 8, cin->samplesPerLine );
					data++;
					blit2_32( (byte *)&cin->vq2[( *data ) * 8], status[index] + cin->samplesPerLine * 2, cin->samplesPerLine );
					data++;
					blit2_32( (byte *)&cin->vq2[( *data ) * 8], status[index] + cin->samplesPerLine * 2 + 8, cin->samplesPerLine );
					data++;
					break;
				case 0x4000: // motion compensation
					move4_32( status[index] + cin->mcomp[( *data )], status[index], cin->samplesPerLine );
					data++;
					break;
				}
				index++;
			}
			break;
		case 0x4000: // motion compensation
			move8_32( status[index] + cin->mcomp[( *data )], status[index], cin->samplesPerLine );
			data++;
			index += 5;
			break;
		case 0x0000:
			index += 5;
			break;
		}
	} while ( status[index] != NULL );
}

static void ROQ_GenYUVTables( void );

__declspec( dllexport ) cdapfn_t CDAPFN0506_ROQ_GenYUVTables = { CDAPFN_MAGIC, 3, sizeof( cdapfn_t ), ROQ_GenYUVTables, 3, { 0 }, 1 };

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void ROQ_GenYUVTables( void ) {
	float t_ub, t_vr, t_ug, t_vg;
	long i;

	t_ub = ( 1.77200f / 2.0f ) * (float)( 1 << 6 ) + 0.5f;
	t_vr = ( 1.40200f / 2.0f ) * (float)( 1 << 6 ) + 0.5f;
	t_ug = ( 0.34414f / 2.0f ) * (float)( 1 << 6 ) + 0.5f;
	t_vg = ( 0.71414f / 2.0f ) * (float)( 1 << 6 ) + 0.5f;
	for ( i = 0; i < 256; i++ ) {
		float x = (float)( 2 * i - 255 );

		cin->ROQ_UB_tab[i] = (long)( ( t_ub * x ) + ( 1 << 5 ) );
		cin->ROQ_VR_tab[i] = (long)( ( t_vr * x ) + ( 1 << 5 ) );
		cin->ROQ_UG_tab[i] = (long)( ( -t_ug * x ) );
		cin->ROQ_VG_tab[i] = (long)( ( -t_vg * x ) + ( 1 << 5 ) );
		cin->ROQ_YY_tab[i] = (long)( ( i << 6 ) | ( i >> 2 ) );
	}
	if ( !CDAPFN0506_ROQ_GenYUVTables.type ) {
		CDAPFN0506_ROQ_GenYUVTables.func();
	}
}

#define VQ2TO4(a,b,c,d) { \
	*c++ = a[0];	\
	*d++ = a[0];	\
	*d++ = a[0];	\
	*c++ = a[1];	\
	*d++ = a[1];	\
	*d++ = a[1];	\
	*c++ = b[0];	\
	*d++ = b[0];	\
	*d++ = b[0];	\
	*c++ = b[1];	\
	*d++ = b[1];	\
	*d++ = b[1];	\
	*d++ = a[0];	\
	*d++ = a[0];	\
	*d++ = a[1];	\
	*d++ = a[1];	\
	*d++ = b[0];	\
	*d++ = b[0];	\
	*d++ = b[1];	\
	*d++ = b[1];	\
	a += 2; b += 2; }

#define VQ2TO2(a,b,c,d) { \
	*c++ = *a;	\
	*d++ = *a;	\
	*d++ = *a;	\
	*c++ = *b;	\
	*d++ = *b;	\
	*d++ = *b;	\
	*d++ = *a;	\
	*d++ = *a;	\
	*d++ = *b;	\
	*d++ = *b;	\
	a++; b++; }

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static unsigned short yuv_to_rgb( long y, long u, long v ) {
	long r, g, b, YY = (long)( cin->ROQ_YY_tab[( y )] );

	r = ( YY + cin->ROQ_VR_tab[v] ) >> 9;
	g = ( YY + cin->ROQ_UG_tab[u] + cin->ROQ_VG_tab[v] ) >> 8;
	b = ( YY + cin->ROQ_UB_tab[u] ) >> 9;

	if ( r < 0 ) r = 0; if ( g < 0 ) g = 0; if ( b < 0 ) b = 0;
	if ( r > 31 ) r = 31; if ( g > 63 ) g = 63; if ( b > 31 ) b = 31;

	return (unsigned short)( ( r << 11 ) + ( g << 5 ) + ( b ) );
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static unsigned int yuv_to_rgb24( long y, long u, long v ) {
	long r, g, b, YY = (long)( cin->ROQ_YY_tab[( y )] );

	r = ( YY + cin->ROQ_VR_tab[v] ) >> 6;
	g = ( YY + cin->ROQ_UG_tab[u] + cin->ROQ_VG_tab[v] ) >> 6;
	b = ( YY + cin->ROQ_UB_tab[u] ) >> 6;

	if ( r < 0 ) r = 0; if ( g < 0 ) g = 0; if ( b < 0 ) b = 0;
	if ( r > 255 ) r = 255; if ( g > 255 ) g = 255; if ( b > 255 ) b = 255;

	return LittleLong( ( r ) + ( g << 8 ) + ( b << 16 ) ); //+(255<<24));
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void decodeCodeBook( byte *input, unsigned short roq_flags ) {
	long	i, j, two, four;
	unsigned short	*aptr, *bptr, *cptr, *dptr;
	long	y0, y1, y2, y3, cr, cb;
	byte	*bbptr, *baptr, *bcptr, *bdptr;
	unsigned int *iaptr, *ibptr, *icptr, *idptr;

	if ( !roq_flags ) {
		two = four = 256;
	} else {
		two = roq_flags >> 8;
		if ( !two ) two = 256;
		four = roq_flags & 0xff;
	}

	four *= 2;

	bptr = (unsigned short *)cin->vq2;

	if ( !cin->half ) {
		if ( !cin->smootheddouble ) {
			//
			// normal height
			//
			if ( cin->samplesPerPixel == 2 ) {
				for ( i = 0; i < two; i++ ) {
					y0 = (long)*input++;
					y1 = (long)*input++;
					y2 = (long)*input++;
					y3 = (long)*input++;
					cr = (long)*input++;
					cb = (long)*input++;
					*bptr++ = yuv_to_rgb( y0, cr, cb );
					*bptr++ = yuv_to_rgb( y1, cr, cb );
					*bptr++ = yuv_to_rgb( y2, cr, cb );
					*bptr++ = yuv_to_rgb( y3, cr, cb );
				}

				cptr = (unsigned short *)cin->vq4;
				dptr = (unsigned short *)cin->vq8;

				for ( i = 0; i < four; i++ ) {
					aptr = (unsigned short *)cin->vq2 + ( *input++ ) * 4;
					bptr = (unsigned short *)cin->vq2 + ( *input++ ) * 4;
					for ( j = 0; j < 2; j++ )
						VQ2TO4( aptr, bptr, cptr, dptr );
				}
			} else if ( cin->samplesPerPixel == 4 ) {
				ibptr = (unsigned int *)bptr;
				for ( i = 0; i < two; i++ ) {
					y0 = (long)*input++;
					y1 = (long)*input++;
					y2 = (long)*input++;
					y3 = (long)*input++;
					cr = (long)*input++;
					cb = (long)*input++;
					*ibptr++ = yuv_to_rgb24( y0, cr, cb );
					*ibptr++ = yuv_to_rgb24( y1, cr, cb );
					*ibptr++ = yuv_to_rgb24( y2, cr, cb );
					*ibptr++ = yuv_to_rgb24( y3, cr, cb );
				}

				icptr = (unsigned int *)cin->vq4;
				idptr = (unsigned int *)cin->vq8;

				for ( i = 0; i < four; i++ ) {
					iaptr = (unsigned int *)cin->vq2 + ( *input++ ) * 4;
					ibptr = (unsigned int *)cin->vq2 + ( *input++ ) * 4;
					for ( j = 0; j < 2; j++ )
						VQ2TO4( iaptr, ibptr, icptr, idptr );
				}
			} else if ( cin->samplesPerPixel == 1 ) {
				bbptr = (byte *)bptr;
				for ( i = 0; i < two; i++ ) {
					*bbptr++ = cin->gray[*input++];
					*bbptr++ = cin->gray[*input++];
					*bbptr++ = cin->gray[*input++];
					*bbptr++ = cin->gray[*input];
					input += 3;
				}

				bcptr = (byte *)cin->vq4;
				bdptr = (byte *)cin->vq8;

				for ( i = 0; i < four; i++ ) {
					baptr = (byte *)cin->vq2 + ( *input++ ) * 4;
					bbptr = (byte *)cin->vq2 + ( *input++ ) * 4;
					for ( j = 0; j < 2; j++ )
						VQ2TO4( baptr, bbptr, bcptr, bdptr );
				}
			}
		} else {
			//
			// double height, smoothed
			//
			if ( cin->samplesPerPixel == 2 ) {
				for ( i = 0; i < two; i++ ) {
					y0 = (long)*input++;
					y1 = (long)*input++;
					y2 = (long)*input++;
					y3 = (long)*input++;
					cr = (long)*input++;
					cb = (long)*input++;
					*bptr++ = yuv_to_rgb( y0, cr, cb );
					*bptr++ = yuv_to_rgb( y1, cr, cb );
					*bptr++ = yuv_to_rgb( ( ( y0 * 3 ) + y2 ) / 4, cr, cb );
					*bptr++ = yuv_to_rgb( ( ( y1 * 3 ) + y3 ) / 4, cr, cb );
					*bptr++ = yuv_to_rgb( ( y0 + ( y2 * 3 ) ) / 4, cr, cb );
					*bptr++ = yuv_to_rgb( ( y1 + ( y3 * 3 ) ) / 4, cr, cb );
					*bptr++ = yuv_to_rgb( y2, cr, cb );
					*bptr++ = yuv_to_rgb( y3, cr, cb );
				}

				cptr = (unsigned short *)cin->vq4;
				dptr = (unsigned short *)cin->vq8;

				for ( i = 0; i < four; i++ ) {
					aptr = (unsigned short *)cin->vq2 + ( *input++ ) * 8;
					bptr = (unsigned short *)cin->vq2 + ( *input++ ) * 8;
					for ( j = 0; j < 2; j++ ) {
						VQ2TO4( aptr, bptr, cptr, dptr );
						VQ2TO4( aptr, bptr, cptr, dptr );
					}
				}
			} else if ( cin->samplesPerPixel == 4 ) {
				ibptr = (unsigned int *)bptr;
				for ( i = 0; i < two; i++ ) {
					y0 = (long)*input++;
					y1 = (long)*input++;
					y2 = (long)*input++;
					y3 = (long)*input++;
					cr = (long)*input++;
					cb = (long)*input++;
					*ibptr++ = yuv_to_rgb24( y0, cr, cb );
					*ibptr++ = yuv_to_rgb24( y1, cr, cb );
					*ibptr++ = yuv_to_rgb24( ( ( y0 * 3 ) + y2 ) / 4, cr, cb );
					*ibptr++ = yuv_to_rgb24( ( ( y1 * 3 ) + y3 ) / 4, cr, cb );
					*ibptr++ = yuv_to_rgb24( ( y0 + ( y2 * 3 ) ) / 4, cr, cb );
					*ibptr++ = yuv_to_rgb24( ( y1 + ( y3 * 3 ) ) / 4, cr, cb );
					*ibptr++ = yuv_to_rgb24( y2, cr, cb );
					*ibptr++ = yuv_to_rgb24( y3, cr, cb );
				}

				icptr = (unsigned int *)cin->vq4;
				idptr = (unsigned int *)cin->vq8;

				for ( i = 0; i < four; i++ ) {
					iaptr = (unsigned int *)cin->vq2 + ( *input++ ) * 8;
					ibptr = (unsigned int *)cin->vq2 + ( *input++ ) * 8;
					for ( j = 0; j < 2; j++ ) {
						VQ2TO4( iaptr, ibptr, icptr, idptr );
						VQ2TO4( iaptr, ibptr, icptr, idptr );
					}
				}
			} else if ( cin->samplesPerPixel == 1 ) {
				bbptr = (byte *)bptr;
				for ( i = 0; i < two; i++ ) {
					y0 = (long)*input++;
					y1 = (long)*input++;
					y2 = (long)*input++;
					y3 = (long)*input;
					input += 3;
					*bbptr++ = cin->gray[y0];
					*bbptr++ = cin->gray[y1];
					*bbptr++ = cin->gray[( ( y0 * 3 ) + y2 ) / 4];
					*bbptr++ = cin->gray[( ( y1 * 3 ) + y3 ) / 4];
					*bbptr++ = cin->gray[( y0 + ( y2 * 3 ) ) / 4];
					*bbptr++ = cin->gray[( y1 + ( y3 * 3 ) ) / 4];
					*bbptr++ = cin->gray[y2];
					*bbptr++ = cin->gray[y3];
				}

				bcptr = (byte *)cin->vq4;
				bdptr = (byte *)cin->vq8;

				for ( i = 0; i < four; i++ ) {
					baptr = (byte *)cin->vq2 + ( *input++ ) * 8;
					bbptr = (byte *)cin->vq2 + ( *input++ ) * 8;
					for ( j = 0; j < 2; j++ ) {
						VQ2TO4( baptr, bbptr, bcptr, bdptr );
						VQ2TO4( baptr, bbptr, bcptr, bdptr );
					}
				}
			}
		}
	} else {
		//
		// 1/4 screen
		//
		if ( cin->samplesPerPixel == 2 ) {
			for ( i = 0; i < two; i++ ) {
				y0 = (long)*input;
				input += 2;
				y2 = (long)*input;
				input += 2;
				cr = (long)*input++;
				cb = (long)*input++;
				*bptr++ = yuv_to_rgb( y0, cr, cb );
				*bptr++ = yuv_to_rgb( y2, cr, cb );
			}

			cptr = (unsigned short *)cin->vq4;
			dptr = (unsigned short *)cin->vq8;

			for ( i = 0; i < four; i++ ) {
				aptr = (unsigned short *)cin->vq2 + ( *input++ ) * 2;
				bptr = (unsigned short *)cin->vq2 + ( *input++ ) * 2;
				for ( j = 0; j < 2; j++ ) {
					VQ2TO2( aptr, bptr, cptr, dptr );
				}
			}
		} else if ( cin->samplesPerPixel == 1 ) {
			bbptr = (byte *)bptr;

			for ( i = 0; i < two; i++ ) {
				*bbptr++ = cin->gray[*input];
				input += 2;
				*bbptr++ = cin->gray[*input];
				input += 4;
			}

			bcptr = (byte *)cin->vq4;
			bdptr = (byte *)cin->vq8;

			for ( i = 0; i < four; i++ ) {
				baptr = (byte *)cin->vq2 + ( *input++ ) * 2;
				bbptr = (byte *)cin->vq2 + ( *input++ ) * 2;
				for ( j = 0; j < 2; j++ ) {
					VQ2TO2( baptr, bbptr, bcptr, bdptr );
				}
			}
		} else if ( cin->samplesPerPixel == 4 ) {
			ibptr = (unsigned int *)bptr;
			for ( i = 0; i < two; i++ ) {
				y0 = (long)*input;
				input += 2;
				y2 = (long)*input;
				input += 2;
				cr = (long)*input++;
				cb = (long)*input++;
				*ibptr++ = yuv_to_rgb24( y0, cr, cb );
				*ibptr++ = yuv_to_rgb24( y2, cr, cb );
			}

			icptr = (unsigned int *)cin->vq4;
			idptr = (unsigned int *)cin->vq8;

			for ( i = 0; i < four; i++ ) {
				iaptr = (unsigned int *)cin->vq2 + ( *input++ ) * 2;
				ibptr = (unsigned int *)cin->vq2 + ( *input++ ) * 2;
				for ( j = 0; j < 2; j++ ) {
					VQ2TO2( iaptr, ibptr, icptr, idptr );
				}
			}
		}
	}
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void recurseQuad( long startX, long startY, long quadSize, long xOff, long yOff ) {
	byte *scroff;
	long bigx, bigy, lowx, lowy, useY;
	long offset;

	offset = cin->screenDelta;

	lowx = lowy = 0;
	bigx = cin->xsize;
	bigy = cin->ysize;

	if ( bigx > DEFAULT_CIN_WIDTH ) bigx = DEFAULT_CIN_WIDTH;
	if ( bigy > DEFAULT_CIN_HEIGHT ) bigy = DEFAULT_CIN_HEIGHT;

	if ( ( startX >= lowx ) && ( startX + quadSize ) <= ( bigx ) && ( startY + quadSize ) <= ( bigy ) && ( startY >= lowy ) && quadSize <= MAXSIZE ) {
		useY = startY;
		scroff = cin->linbuf + ( useY + ( ( DEFAULT_CIN_HEIGHT - bigy ) >> 1 ) + yOff ) * ( cin->samplesPerLine ) + ( ( ( startX + xOff ) ) * cin->samplesPerPixel );

		cin->qStatus[0][cin->onQuad] = scroff;
		cin->qStatus[1][cin->onQuad++] = scroff + offset;
	}

	if ( quadSize != MINSIZE ) {
		quadSize >>= 1;
		recurseQuad( startX, startY, quadSize, xOff, yOff );
		recurseQuad( startX + quadSize, startY, quadSize, xOff, yOff );
		recurseQuad( startX, startY + quadSize, quadSize, xOff, yOff );
		recurseQuad( startX + quadSize, startY + quadSize, quadSize, xOff, yOff );
	}
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void setupQuad( long xOff, long yOff ) {
	long numQuadCels, i, x, y;
	byte *temp;

	numQuadCels = (unsigned long)( cin->xsize * cin->ysize ) / 16;
	numQuadCels += numQuadCels / 4;
	numQuadCels += 64; // for overflow

	cin->onQuad = 0;

	for ( y = 0; y < (long)cin->ysize; y += 16 )
		for ( x = 0; x < (long)cin->xsize; x += 16 )
			recurseQuad( x, y, 16, xOff, yOff );

	temp = NULL;

	for ( i = ( numQuadCels - 64 ); i < numQuadCels; i++ ) {
		cin->qStatus[0][i] = temp; // eoq
		cin->qStatus[1][i] = temp; // eoq
	}
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void readQuadInfo( byte *qData ) {
	cin->xsize = qData[0] + qData[1] * 256;
	cin->ysize = qData[2] + qData[3] * 256;
	cin->maxsize = qData[4] + qData[5] * 256;
	cin->minsize = qData[6] + qData[7] * 256;

	cin->half = qfalse;
	cin->smootheddouble = qfalse;

	cin->VQ0 = cin->VQNormal;
	cin->VQ1 = cin->VQBuffer;
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void RoQPrepMcomp( long xoff, long yoff ) {
	long i, j, x, y, temp, temp2;

	i = cin->samplesPerLine; j = cin->samplesPerPixel;
	if ( cin->xsize == ( cin->ysize * 4 ) && !cin->half ) { j = j + j; i = i + i; }

	for ( y = 0; y < 16; y++ ) {
		temp2 = ( y + yoff - 8 ) * i;
		for ( x = 0; x < 16; x++ ) {
			temp = ( x + xoff - 8 ) * j;
			cin->mcomp[( x * 16 ) + y] = cin->normalBuffer0 - ( temp2 + temp );
		}
	}
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void initRoQ( void ) {
	cin->VQNormal = blitVQQuad32fs;
	cin->VQBuffer = blitVQQuad32fs;
	cin->samplesPerPixel = 4;
	cin->samplesPerLine = DEFAULT_CIN_WIDTH * cin->samplesPerPixel;
	cin->screenDelta = DEFAULT_CIN_HEIGHT * cin->samplesPerLine;
	ROQ_GenYUVTables();
	RllSetupTable();
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static byte *RoQFetchInterlaced( long *src ) {
	long	*dst;
	int		i;

	dst = (long *)cin->buf2;
	for ( i = 0; i < 256 * 256; i++ ) {
		*dst++ = *src;
		src += 2;
	}

	return cin->buf2;
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void RoQInterrupt( byte *framedata ) {
	if ( cin->RoQPlayed >= cin->ROQSize ) {
		if ( cin->holdAtEnd == qfalse ) {
			cin->status = FMV_EOF;
		} else {
			cin->status = FMV_IDLE;
		}
		return;
	}

//
// new frame is ready
//
redump:
	switch ( cin->roq_id ) {
	case ROQ_QUAD_VQ:
		if ( ( cin->numQuads & 1 ) ) {
			cin->normalBuffer0 = cin->t[1];
			RoQPrepMcomp( cin->roqF0, cin->roqF1 );
			cin->VQ1( (byte **)cin->qStatus[1], framedata );
			if ( !cin->interlaced ) {
				cin->buf = cin->linbuf + cin->screenDelta;
			} else {
				cin->buf = RoQFetchInterlaced( (long *)( cin->linbuf + cin->screenDelta ) );
			}
		} else {
			cin->normalBuffer0 = cin->t[0];
			RoQPrepMcomp( cin->roqF0, cin->roqF1 );
			cin->VQ0( (byte **)cin->qStatus[0], framedata );
			if ( !cin->interlaced ) {
				cin->buf = cin->linbuf;
			} else {
				cin->buf = RoQFetchInterlaced( (long *)cin->linbuf );
			}
		}
		if ( cin->numQuads == 0 ) { // first frame
			memcpy( cin->linbuf + cin->screenDelta, cin->linbuf, cin->samplesPerLine * cin->ysize );
		}
		cin->numQuads++;
		break;
	case ROQ_CODEBOOK:
		decodeCodeBook( framedata, (unsigned short)cin->roq_flags );
		break;
	case ZA_SOUND_MONO:
		RllDecodeMonoToMono( framedata, cin->sbuf, cin->RoQFrameSize, 0, (unsigned short)cin->roq_flags );
		break;
	case ZA_SOUND_STEREO:
		RllDecodeStereoToStereo( framedata, cin->sbuf, cin->RoQFrameSize, 0, (unsigned short)cin->roq_flags );
		break;
	case ROQ_QUAD_INFO:
		if ( cin->numQuads == -1 ) {
			readQuadInfo( framedata );
			if ( cin->ysize > DEFAULT_CIN_HEIGHT || cin->xsize * cin->ysize / 16 + cin->xsize * cin->ysize / 64 + 64 > 16384 ) {
				cin->status = FMV_EOF;
				return;
			}
			setupQuad( cin->xOff, cin->yOff );
			cin->startTime = Com_Milliseconds();
		}
		if ( cin->numQuads != 1 ) cin->numQuads = 0;
		break;
	case ROQ_PACKET:
		cin->inMemory = cin->roq_flags;
		cin->RoQFrameSize = 0; // for header
		break;
	case ROQ_QUAD_HANG:
		cin->RoQFrameSize = 0;
		break;
	case ROQ_QUAD_JPEG:
		break;
	default:
		cin->status = FMV_EOF;
		break;
	}
//
// read in next frame data
//
	if ( cin->RoQPlayed >= cin->ROQSize ) {
		if ( cin->holdAtEnd == qfalse ) {
			cin->status = FMV_EOF;
		} else {
			cin->status = FMV_IDLE;
		}
		return;
	}

	framedata += cin->RoQFrameSize;
	cin->roq_id = framedata[0] + framedata[1] * 256;
	cin->RoQFrameSize = framedata[2] + framedata[3] * 256 + framedata[4] * 65536;
	cin->roq_flags = framedata[6] + framedata[7] * 256;
	cin->roqF0 = (char)framedata[7];
	cin->roqF1 = (char)framedata[6];

	if ( cin->RoQFrameSize > 65536 || cin->roq_id == 0x1084 ) {
		Com_DPrintf( "roq_size>65536||roq_id==0x1084\n" );
		cin->status = FMV_EOF;
		return;
	}
	if ( cin->inMemory && ( cin->status != FMV_EOF ) ) { cin->inMemory--; framedata += 8; goto redump; }
//
// one more frame hits the dust
//
	Sys_StreamedRead( cin->file, cin->RoQFrameSize + 8, 1, cin->iFile );
	cin->RoQPlayed += cin->RoQFrameSize + 8;
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void RoQ_init( void ) {
	cin->startTime = Com_Milliseconds();
	cin->RoQPlayed = 24;
/*	get frame rate */
	cin->roqFPS = cin->file[6] + cin->file[7] * 256;
	if ( !cin->roqFPS ) cin->roqFPS = 30;
	cin->numQuads = -1;
	cin->roq_id = cin->file[8] + cin->file[9] * 256;
	cin->RoQFrameSize = cin->file[10] + cin->file[11] * 256 + cin->file[12] * 65536;
	cin->roq_flags = cin->file[14] + cin->file[15] * 256;
	if ( cin->RoQFrameSize <= 65536 && cin->RoQFrameSize != 0 ) {
		cin->xOff = 0;
		cin->yOff = 0;
		cin->t[0] = cin->screenDelta;
		cin->t[1] = -cin->screenDelta;
	}
}

/******************************************************************************
*
* Function:		
*
* Description:	
*
******************************************************************************/

static void RoQShutdown( void ) {
	int stage = cin->introStage;
	int flag = cin->setIntroStage;
	int semicolon = 0;
	const char *s;

	if ( cin->status == FMV_IDLE ) {
		return;
	}

	Com_DPrintf( "finished cinematic\n" );
	cin->status = FMV_IDLE;
	Sys_EndStreamedFile( cin->iFile );
	FS_FCloseFile( cin->iFile );
	S_MILES_ReleaseMP3Memory();
	cls.state = CA_DISCONNECTED;
	// we can't just do a vstr nextmap, because
	// if we are aborting the intro cinematic with
	// a devmap command, nextmap would be valid by
	// the time it was referenced
	s = Cvar_VariableString( "nextmap" );
	if ( s[0] ) {
		if ( s[0] == ';' ) {
			semicolon = 1;
		}
		Cbuf_ExecuteText( EXEC_APPEND, va( " map %s\n", s ) );
		Cvar_Set( "nextmap", "" );
		if ( semicolon ) {
			Hunk_ClearTempMemory();
			return;
		}
	}

	Hunk_ClearTempMemory();
	if ( flag ) {
		SetIntroStage( stage );
		Cbuf_AddText( "_intro\n" );
	} else {
		SetIntroStage( 100 );
		Cbuf_AddText( "_intro\n" );
	}
}

void SCR_StopCinematic( void ) {
	if ( cls.state == CA_CINEMATIC ) {
		cin->status = FMV_EOF;
		cin->setIntroStage = 0;
		RoQShutdown();
	}
}

void SCR_RunCinematic( void ) {
	if ( cls.state != CA_CINEMATIC ) {
		return;
	}

	if ( cin->status == FMV_IDLE ) {
		return;
	}

	cin->tfps = (unsigned long)( ( Com_Milliseconds() - cin->startTime ) * cin->roqFPS ) / 1000;
	while ( cin->tfps != cin->numQuads && cin->status == FMV_PLAY ) {
		RoQInterrupt( cin->file );
	}

	if ( cin->status == FMV_EOF ) {
		RoQShutdown();
	}
}

void CL_PlayCinematic( const char *arg, const char *s ) {
	char	filename[MAX_OSPATH];
	unsigned short RoQID;

	if ( cls.state == CA_CINEMATIC ) {
		return;
	}

	CL_StartHunkUsers();
	S_StopAllSounds( qtrue );
	UI_ClearState();
	cin = Hunk_AllocateTempMemory( sizeof( cinematics_t ) );
	memset( cin, 0, sizeof( cinematics_t ) );
	cin->ROQSize = 0;
	Com_sprintf( filename, sizeof( filename ), "video/%s", arg );
	cin->ROQSize = FS_FOpenFileRead( filename, &cin->iFile, qtrue, qfalse );
	if ( cin->ROQSize <= 0 ) {
		Com_DPrintf( "play(%s), ROQSize<=0\n", arg );
		return;
	}

	if ( ( s && s[0] == '1' ) || !Q_stricmp( arg, "demoend.roq" ) || !Q_stricmp( arg, "end.roq" ) ) {
		cin->holdAtEnd = qtrue;
	}

	SV_Shutdown( "" );
	Cvar_Set( "paused", "0" );
	cin->setIntroStage = 0;
	if ( s && s[0] == '2' ) {
		cin->setIntroStage = 1;
		cin->introStage = s[1] - '0';
	}

	COM_StripExtension( filename, filename );
	strcat( filename, ".mp3" );
	if ( !S_MILES_Preload_MP3File( filename ) ) {
		Com_Printf( "ERROR: Could not preload mp3 file %s.\n", filename );
	}

	initRoQ();
	FS_Read( cin->file, 16, cin->iFile );
	RoQID = (unsigned short)( cin->file[0] ) + (unsigned short)( cin->file[1] ) * 256;
	if ( RoQID == 0x1084 ) {
		RoQ_init();
		if ( cin->RoQFrameSize > 65536 ) {
			Com_DPrintf( "roq_size>65536\n" );
			cin->status = FMV_EOF;
			RoQShutdown();
			return;
		}
		FS_Read( cin->file, cin->RoQFrameSize + 8, cin->iFile );
		Sys_BeginStreamedFile( cin->iFile, 0x10000 );
		cin->status = FMV_PLAY;
		Com_Printf( "trFMV::play(), playing %s\n", arg );
		cls.state = CA_CINEMATIC;
		UI_CloseConsole();
		if ( glConfig.hardwareType == GLHW_RAGEPRO || glConfig.maxTextureSize <= 256 ) {
			cin->interlaced = qtrue;
		}

		S_Update();
		do {
			SCR_RunCinematic();
		} while ( !cin->buf && cin->status == FMV_PLAY ); // wait for first frame (load codebook and sound)
		if ( !S_MILES_Play_LoadedMP3( 0 ) ) {
			Com_Printf( "ERROR: Could not play preloaded MP3.\n" );
			return;
		}
	} else {
		Com_DPrintf( "trFMV::play(), invalid RoQ ID\n" );
		RoQShutdown();
	}
}

void CL_PlayCinematic_f( void ) {
	char	*arg, *s;

	if ( cls.state == CA_CINEMATIC ) {
		return;
	}

	arg = Cmd_Argv( 1 );
	Com_DPrintf( "SCR_PlayCinematic( %s )\n", arg );
	s = Cmd_Argv( 2 );
	if ( !strcmp( arg, "ending.roq" ) ) {
		Sys_UnlockAchievement( 50 );
	}

	CL_PlayCinematic( arg, s );
}

/*
================
SCR_AdjustFrom640

Adjusted for resolution and screen aspect ratio
================
*/
void SCR_AdjustFrom640( float *x, float *y, float *w, float *h ) {
	float xscale, yscale;

	xscale = UI_GetWidthScale();
	yscale = UI_GetHeightScale();
	if ( x ) {
		*x = *x * xscale + UI_GetWidthOffset();
	}
	if ( y ) {
		*y *= yscale;
	}
	if ( w ) {
		*w *= xscale;
	}
	if ( h ) {
		*h *= yscale;
	}
}

void SCR_DrawCinematic( void ) {
	vec4_t	color = { 0, 0, 0, 1 };
	float	x, y, w, h;

	if ( cin->buf ) {
		x = 0;
		y = 0;
		w = 640;
		h = 480;
		SCR_AdjustFrom640( &x, &y, &w, &h );

		re.SetColor( color );
		re.DrawBox( 0, 0, w, y );
		re.DrawBox( 0, y + h, w, y );

		color[0] = color[1] = color[2] = color[3] = 1;
		re.SetColor( color );

		if ( !cin->interlaced ) {
			re.DrawStretchRaw( (int)x, (int)y, (int)w, (int)h, DEFAULT_CIN_WIDTH, DEFAULT_CIN_HEIGHT, cin->buf );
		} else {
			re.DrawStretchRaw( (int)x, (int)y, (int)w, (int)h, 256, 256, cin->buf );
		}
	}
}
