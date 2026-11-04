//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Generic Stack object.
//

#ifndef __STACK_H__
#define __STACK_H__

#include "container.h"

template <class Type>
class StackNode {
public:
	Type       data;
	StackNode *next;

	StackNode( Type d );
};

template <class Type>
inline StackNode<Type>::StackNode( Type d ) : data( d ) {
	next = NULL;
}

template <class Type>
class Stack {
private:
	StackNode<Type> *head;

public:
	Stack();
	~Stack<Type>();
	void Clear( void );
	void Push( Type data );
	bool Empty( void );
	Type Pop( void );
	Type Top( void );
};

template <class Type>
inline Stack<Type>::Stack() {
	head = NULL;
}

template <class Type>
inline Stack<Type>::~Stack() {
	Clear();
}

template <class Type>
inline void Stack<Type>::Push( Type data ) {
	StackNode<Type> *tmp;

	tmp = new StackNode<Type>( data );
	if ( !tmp ) {
		assert( NULL );
		CONTAINER_Error( ERR_DROP, "Stack::Push : Out of memory" );
	}

	tmp->next = head;
	head = tmp;
}

template <class Type>
inline void Stack<Type>::Clear( void ) {
	while ( !Empty() ) {
		Pop();
	}
}

template <class Type>
inline bool Stack<Type>::Empty( void ) {
	if ( head == NULL ) {
		return true;
	}
	return false;
}

template <class Type>
inline Type Stack<Type>::Pop( void ) {
	Type             ret;
	StackNode<Type> *node;

	if ( !head ) {
		return NULL;
	}

	node = head;
	ret = node->data;
	head = node->next;

	delete node;

	return ret;
}

template <class Type>
inline Type Stack<Type>::Top( void ) {
	if ( !head ) {
		return NULL;
	}

	return head->data;
}

#endif /* stack.h */
