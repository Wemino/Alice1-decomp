#include "g_local.h"
#include "weaputils.h"

class cannonball : public Projectile {
public:
	cannonball();
	CLASS_PROTOTYPE( cannonball );

	void         Archive( Archiver &arc );
	virtual void Touch( Event *ev );
};

cannonball::cannonball() {
}

void cannonball::Archive( Archiver &arc ) {
	Projectile::Archive( arc );
}

void cannonball::Touch( Event *ev ) {
	str         realname;
	Entity     *other;
	Entity     *owner;
	Animate    *fx;
	Projectile *proj;
	Event      *event;

	if ( HitSky() ) {
		ProperRemove();
		return;
	}

	owner = G_GetEntity( this->owner );
	if ( level.impact_trace.ent ) {
		other = level.impact_trace.ent->entity;
		if ( !other->takedamage ) {
			DoDecal();
			fx = new Animate;
			fx->setModel( "fx_blundersplode_wall.tik" );
			fx->setOrigin( origin );
			Vector dir( level.impact_trace.plane.normal );
			fx->setAngles( dir.toAngles() );
			fx->avelocity[1] = 1200;
			event = new Event( EV_Resize );
			event->AddFloat( 0 );
			event->AddFloat( 0.3f );
			event->AddFloat( 0.15f );
			event->AddFloat( 3 );
			event->AddInteger( 0 );
			fx->ProcessEvent( event );
			fx->PostEvent( EV_Remove, 0.7f );
			proj = new Projectile;
			proj->setModel( "fx_blundersplode_stage2.tik" );
			proj->setOrigin( origin );
			proj->setAngles( dir.toAngles() );
			proj->avelocity[1] = 1200;
			event = new Event( EV_Anim );
			event->AddString( "idle" );
			proj->PostEvent( event, 1.5f );
			proj->PostEvent( EV_Remove, 1.9f );
		} else {
			DoDecal();
			fx = new Animate;
			fx->setModel( "fx_blundersplode_wall.tik" );
			fx->setOrigin( origin );
			Vector dir( 0, 0, 1 );
			fx->setAngles( dir.toAngles() );
			fx->avelocity[1] = 1200;
			event = new Event( EV_Resize );
			event->AddFloat( 0 );
			event->AddFloat( 0.3f );
			event->AddFloat( 0.15f );
			event->AddFloat( 3 );
			event->AddInteger( 0 );
			fx->ProcessEvent( event );
			fx->PostEvent( EV_Remove, 0.7f );
			proj = new Projectile;
			proj->setModel( "fx_blundersplode_person.tik" );
			proj->setOrigin( origin );
			proj->setAngles( dir.toAngles() );
			proj->avelocity[1] = 1200;
			event = new Event( EV_Anim );
			event->AddString( "idle" );
			proj->PostEvent( event, 1.5f );
			proj->PostEvent( EV_Remove, 1.9f );
		}

		event = new Event( EV_Projectile_Explode );
		event->AddEntity( owner );
		ProcessEvent( event );
		ProperRemove();
	}
}

CLASS_DECLARATION( Projectile, cannonball, NULL ) {
	{ NULL, NULL }
};
