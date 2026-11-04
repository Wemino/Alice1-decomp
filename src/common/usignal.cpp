#include "uiwidget.h"

CLASS_DECLARATION( Listener, USignal, NULL ) {
	{ NULL, NULL }
};

UConnection::UConnection( Event &inevent, Event &outevent ) : m_inevent( inevent ), m_outevent( outevent ) {
}

bool UConnection::AddListener( Listener *object, Event &ev ) {
	Event *event;

	if ( !object ) {
		return false;
	}

	SafePtr<Listener> listener( object );
	if ( m_listeners.ObjectInList( listener ) ) {
		return false;
	}

	m_listeners.AddObject( listener );
	event = new Event( ev );
	m_events.AddObject( event );

	return true;
}

bool UConnection::SendEvent( Listener *source, Event &ev ) {
	int       i;
	int       j;
	int       numlisteners;
	int       numargs;
	bool      sent;
	Listener *object;
	Event    *event;

	sent = false;
	numlisteners = m_listeners.NumObjects();
	numargs = ev.NumArgs();
	for ( i = numlisteners; i > 0; i-- ) {
		object = m_listeners.ObjectAt( i );
		if ( !object ) {
			delete m_events.ObjectAt( i );
			m_listeners.RemoveObjectAt( i );
			m_events.RemoveObjectAt( i );
		} else {
			event = new Event( m_events.ObjectAt( i ) );
			for ( j = 1; j < numargs; j++ ) {
				event->AddToken( ev.GetToken( j ) );
			}

			event->SetSourceObject( source );
			object->ProcessEvent( event );
			sent = true;
		}
	}

	return sent;
}

bool UConnection::RemoveListener( Listener *object ) {
	int index;

	if ( !object ) {
		return false;
	}

	SafePtr<Listener> listener( object );
	if ( !m_listeners.ObjectInList( listener ) ) {
		return false;
	}

	index = m_listeners.IndexOfObject( listener );
	delete m_events.ObjectAt( index );
	m_events.RemoveObjectAt( index );
	m_listeners.RemoveObjectAt( index );

	return true;
}

USignal::~USignal() {
	int i;
	int num;

	num = m_connections.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		delete m_connections.ObjectAt( i );
	}
}

bool USignal::SendSignal( Event &ev ) {
	int          i;
	int          num;
	UConnection *connection;

	num = m_connections.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		connection = m_connections.ObjectAt( i );
		if ( connection->MatchesEvent( ev ) ) {
			return connection->SendEvent( this, ev );
		}
	}

	return false;
}

bool USignal::Connect( Listener *object, Event &inevent, Event &outevent ) {
	int          i;
	int          num;
	UConnection *connection;

	num = m_connections.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		connection = m_connections.ObjectAt( i );
		if ( connection->MatchesEvent( inevent ) ) {
			return connection->AddListener( object, outevent );
		}
	}

	connection = new UConnection( inevent, outevent );
	m_connections.AddObject( connection );

	return connection->AddListener( object, outevent );
}

bool USignal::Disconnect( Listener *object, Event &ev ) {
	int          i;
	int          num;
	UConnection *connection;

	num = m_connections.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		connection = m_connections.ObjectAt( i );
		if ( connection->MatchesEvent( ev ) ) {
			return connection->RemoveListener( object );
		}
	}

	return false;
}

bool USignal::Disconnect( Listener *object ) {
	int          i;
	int          num;
	bool         removed;
	UConnection *connection;

	removed = false;
	num = m_connections.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		connection = m_connections.ObjectAt( i );
		if ( removed || connection->RemoveListener( object ) ) {
			removed = true;
		}
	}

	return removed;
}
