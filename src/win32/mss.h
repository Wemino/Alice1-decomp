#ifndef __MSS_H__
#define __MSS_H__

typedef unsigned long	U32;

typedef struct _SAMPLE		*HSAMPLE;
typedef struct _DIG_DRIVER	*HDIGDRIVER;
typedef U32					HPROVIDER;
typedef U32					HPROENUM;
typedef U32					H3DPOBJECT;
typedef H3DPOBJECT			H3DSAMPLE;

#define HPROENUM_FIRST		0

#define AILCALL			__stdcall

#define SMP_FREE                  0x0001
#define SMP_DONE                  0x0002
#define SMP_PLAYING               0x0004
#define SMP_STOPPED               0x0008
#define SMP_PLAYINGBUTRELEASED    0x0010

#endif
