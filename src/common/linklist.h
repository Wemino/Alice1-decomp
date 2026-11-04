//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
//

#ifndef __linklist_h
#define __linklist_h

#define LL_Add(rootnode, newnode, next, prev) \
   {                                          \
   (newnode)->next = (rootnode);              \
   (newnode)->prev = (rootnode)->prev;        \
   (rootnode)->prev->next = (newnode);        \
   (rootnode)->prev = (newnode);              \
   }

#define LL_Remove(node,next,prev) \
   {                                  \
   node->prev->next = node->next;     \
   node->next->prev = node->prev;     \
   node->next = node;                 \
   node->prev = node;                 \
   }

#define LL_Empty(list,next,prev) \
   (                                 \
   ((list)->next == (list)) &&       \
   ((list)->prev == (list))          \
   )

#define LL_Reset(list,next,prev)    (list)->next = (list)->prev = (list)

#endif
