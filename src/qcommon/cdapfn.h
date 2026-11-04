#ifndef __CDAPFN_H__
#define __CDAPFN_H__

typedef struct {
	unsigned int	magic;
	int				type;
	int				size;
	void			( *func )( void );
	int				flags;
	unsigned char	spare[ 12 ];
	int				version;
	unsigned char	spare2[ 96 ];
} cdapfn_t;

#define CDAPFN_MAGIC	0xd4f70933

#endif
