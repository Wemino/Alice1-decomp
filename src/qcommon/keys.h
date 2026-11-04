#ifndef __KEYS_H__
#define __KEYS_H__

#define	MAX_KEYS		256

typedef struct {
	qboolean	down;
	int			repeats;		// if > 1, it is autorepeating
	char		*binding;
} qkey_t;

#ifdef __cplusplus
extern "C" {
#endif

extern	qkey_t		keys[MAX_KEYS];
extern	qboolean	anykeydown;

char *Key_KeynumToString( int keynum );
void Key_SetBinding( int keynum, const char *binding );
char *Key_GetBinding( int keynum );
const char *Key_GetKeynameForCommand( const char *command );
void Key_GetKeysForCommand( const char *command, int *key1, int *key2 );

#ifdef __cplusplus
}
#endif

#endif
