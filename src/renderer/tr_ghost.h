#ifndef __TR_GHOST_H__
#define __TR_GHOST_H__

#include "tr_container.h"
#include "str.h"
#include "vector.h"

class ParticleEmitter;

class GhostTexture {
public:
	Container<ParticleEmitter *> emitters;
	int                          width;
	int                          height;
	image_t                     *image;
	unsigned int                *texels;
	str                          name;
	int                          blur;
	int                          fade;
	int                          fadeamount;
	int                          bluramount;

	GhostTexture();

	void         SetTexel( int x, int y, unsigned int color );
	void         Burn( void );
	unsigned int ComputeOutCode( int x, int y, int xmin, int xmax, int ymin, int ymax );
	void         ClipAndDrawLine( Vector p0, Vector p1, int color );
	Vector       RotateVector( Vector v, float angle );
	void         GenerateLightning( Vector p1, Vector p2, int color, float angleVar, int numSubdivisions, int maxSubdivisions );
	void         Update( void );
};

class Particle {
public:
	float  starttime;
	float  dietime;
	Vector velocity;
	Vector acceleration;
	Vector wavydir;
	int    wavy;
	float  wavydist;
	float  wavyphase;
	int    srccolor;
	int    dstcolor;
	int    deltared;
	int    deltagreen;
	int    deltablue;
	int    srcred;
	int    srcgreen;
	int    srcblue;
	int    dstred;
	int    dstgreen;
	int    dstblue;
	float  colorrate;
	Vector oldposition;
	float  life;
	float  maxspeed;
	int    swarm;
	int    swarmfreq;
	int    swarmdelta;
	Vector swarmcenter;
	Vector position;
	int    color;

	Particle( Vector pos, Vector vel, Vector acc, int srcColor, int dstColor, float colorRate, int wavy, float wavyDist, float currentTime, float dieTime, float maxspeed, Vector parentOrg, int swarm, int freq, int delta );

	void  Update( float currentTime );
	float GetDieTime( void );
};

class ParticleEmitter {
public:
	float                 starttime;
	float                 lastemittime;
	Vector                position;
	int                   srccolor;
	int                   dstcolor;
	float                 mincolorrate;
	float                 maxcolorrate;
	float                 minrate;
	float                 maxrate;
	float                 minlife;
	float                 maxlife;
	float                 angle;
	float                 anglevar;
	float                 minspeed;
	float                 maxspeed;
	float                 accelangle;
	float                 accelanglevar;
	float                 minaccel;
	float                 maxaccel;
	float                 minwavydist;
	float                 maxwavydist;
	int                   wavy;
	int                   gravitywell;
	float                 gravitywellstrength;
	int                   particles;
	Vector                baseacceleration;
	int                   balllightning;
	int                   minballradius;
	int                   maxballradius;
	float                 lightningvar;
	int                   lightningsubdivisions;
	int                   swarm;
	int                   swarmfreq;
	int                   swarmdelta;
	int                   swarmcount;
	Container<Particle *> particlelist;

	ParticleEmitter();
	ParticleEmitter( Vector position, float minSpeed, float maxSpeed, float angle, float angleVar, float minAccSpeed, float maxAccSpeed, float accAngle, float accAngleVar, float minRate, float maxRate, int srcColor, int dstColor, float minColorRate, float maxColorRate, int wavy, float minWavyDist, float maxWavyDist, float minLife, float maxLife, int particles, int gravityWell, float gravityWellStrength, int ballLightning, int minBallLightningRadius, int maxBallLightningRadius, float lightningVar, int lightningSubdivisions, int swarm, int swarmfreq, int swarmdelta );
	~ParticleEmitter();

	Vector GetPosition( void );
	int    GetSrcColor( void );
	float  GetLightningVar( void );
	int    GetLightningSubdivisions( void );
	float  RandomizeRange( float min, float max );
	float  RandomizeAngle( float angle, float var );
	Vector CalculateDirection( float angle );
	Vector GetVelocity( void );
	Vector GetAcceleration( void );
	float  GetRate( void );
	float  GetColorRate( void );
	int    IsParticles( void );
	int    IsGravityWell( void );
	int    IsBallLightning( void );
	int    IsSwarm( void );
	float  GetWavyDistance( void );
	int    GetBallLightningRadius( void );
	float  GetDieTime( float currentTime );
	void   Load( char **buf_p );
	void   Emit( float currentTime );
};

class GhostManager {
public:
	Container<GhostTexture *> textures;

	GhostManager();
	~GhostManager();
};

extern GhostManager ghostManager;

#endif
