#include "weaputils.h"
#include "player.h"

class bubbles : public Projectile {
public:
	bubbles();
	CLASS_PROTOTYPE( bubbles );

	void         Archive( Archiver &arc );
	virtual void Think( void );
	virtual void Touch( Event *ev );
};

bubbles::bubbles() {
	flags |= FL_THINK;
}

void bubbles::Archive( Archiver &arc ) {
	Projectile::Archive( arc );
}

void bubbles::Touch( Event *ev ) {
	Entity *other;

	other = ev->GetEntity( 1 );
	if ( other == g_entities[0].entity ) {
		( (Player *)other )->ResetDrownTime();
	}
}

CLASS_DECLARATION( Projectile, bubbles, NULL ) {
	{ NULL, NULL }
};
void bubbles::Think( void ) {
	Player *player;

	player = (Player *)g_entities[0].entity;
	if ( player && IsTouching( player ) ) {
		player->ResetDrownTime();
	}

	Projectile::Think();
}

