/* an implementation of arena using linked list.
   license: public domain. */
#ifndef ARENA_H
# define ARENA_H

#include <stdint.h> /* size_t */
#include <stdlib.h> /* abort(), malloc(), and free() */

/* Helper macros. */
#ifndef arena_do_foreach
# define arena_do_foreach(anode, node_type, fn)		\
	do {						\
		struct node *node_type;			\
		node_type = anode;			\
		while (node_type != NULL) {		\
			fn;				\
			node_type = node_type->next;	\
		}					\
	} while (0)
#endif

#ifndef arena_do_free_with
# define arena_do_free_with(a, node_name, fn)			\
	do {							\
		struct node *node_name, *f;			\
		node_name = a;					\
	        while (node_name != NULL) {			\
			fn;					\
			f = node_name;				\
			node_name = node_name->next;		\
			free(f);				\
		}						\
	} while (0)
#endif

/* Unless undef and redefined (which itself is ugly), this will globally
   set the data type. Better cast the data after receiving it from
   arena_do_get(). */
#ifndef NODE_DATA_TYPE
# define NODE_DATA_TYPE     void
#endif

#ifdef ARENA_COMP_STATIC
# define ARENA__INTERNAL_RTYPE    static
#else
# define ARENA__INTERNAL_RTYPE    extern
#endif

struct node {
        NODE_DATA_TYPE *data;
	struct node *next;
};

struct arena {
	struct node *node;
        size_t noffset;
	size_t nsize;
};

enum {
	ARENA_NO_SLOT_LEFT = -1
};

/* Initialize the arena structure. */
ARENA__INTERNAL_RTYPE void arena_do_init(struct arena *a);
/* Add the data at the end of the linked-list. If arena don't have
   enough space, then this will allocate memory, otherwise will reuse
   already existing slots. */
ARENA__INTERNAL_RTYPE void arena_do_push_back(
	struct arena *a, NODE_DATA_TYPE *data);
/* Add the data in the empty slot (if available), otherwise it will
   return ARENA_NO_SLOT_LEFT, and will silently ignore any *_put calls. */
ARENA__INTERNAL_RTYPE int arena_do_put(
	struct arena *a, NODE_DATA_TYPE *data);
/* Retrieve data from the arena (if available), otherwise return NULL. */
ARENA__INTERNAL_RTYPE NODE_DATA_TYPE *arena_do_get(struct arena *a, size_t pos);
/* Allocate number of nodes. */
ARENA__INTERNAL_RTYPE void arena_do_alloc(struct arena *a, size_t len);
/* Extend the size of the number of already existing nodes.
   See the comment below. */
ARENA__INTERNAL_RTYPE void arena_do_realloc(struct arena *a, size_t len);
/* Reset the arena. */
ARENA__INTERNAL_RTYPE void arena_do_reset(struct arena *a);
/* Free the arena. */
ARENA__INTERNAL_RTYPE void arena_do_free(struct arena *a);

#ifdef ARENA_IMPL
/* prototypes. */
ARENA__INTERNAL_RTYPE void arena_do_init(struct arena *a)
{
        a->nsize = a->noffset = 0;
	a->node = NULL;
}

static struct node *arena__internal_create_node(NODE_DATA_TYPE *data)
{
	struct node *node;

	if ((node = (struct node *)malloc(sizeof(struct node))) == NULL)
		abort();
	node->data = data;
	node->next = NULL;
	return (node);
}

ARENA__INTERNAL_RTYPE void arena_do_push_back(struct arena *a, NODE_DATA_TYPE *data)
{
	struct node *t;
	unsigned int i;

	t = a->node;
	if (a->noffset == 0) {
		if (a->node == NULL)
			a->node = arena__internal_create_node(data);
		else
		        t->data = data;
		a->noffset += 1;
		return;
	}
	for (i = 1; i < a->noffset; i++)
		t = t->next;

	if (t->next == NULL)
		t->next = arena__internal_create_node(data);
	else
		t->next->data = data;
        a->noffset += 1;
}

ARENA__INTERNAL_RTYPE void arena_do_alloc(struct arena *a, size_t len)
{
	size_t j;
	struct node *t;

	a->node = arena__internal_create_node(NULL);
	t = a->node;
	for (j = 1; j < len; j++) {
		t->next = arena__internal_create_node(NULL);
		t = t->next;
	}

	a->nsize = len;
}

/* arena_do_realloc() works a little differently than C's realloc().
   Instead of adding previous size and the new size for all the nodes,
   we extend the already existing arena with the new size, that's you
   don't have to provide the size of the all previous nodes. */
ARENA__INTERNAL_RTYPE void arena_do_realloc(struct arena *a, size_t len)
{
	struct node *t;
	size_t i;

	t = a->node;
	while (t->next != NULL)
		t = t->next;
	for (i = 0; i < len; i++) {
		t->next = arena__internal_create_node(NULL);
		t = t->next;
	}
	a->nsize += len;
}

ARENA__INTERNAL_RTYPE int arena_do_put(struct arena *a, NODE_DATA_TYPE *data)
{
	struct node *t;
	size_t i, noffset;

        if (a->node == NULL) return (ARENA_NO_SLOT_LEFT);
	t = a->node;
	noffset = a->noffset;
	while (noffset > 0 && t->data != NULL) {
		if (t->next == NULL) return (ARENA_NO_SLOT_LEFT);
		t = t->next;
		i++;
		noffset--;
	}

	t->data = data;
	a->noffset += 1;
	return (0);
}

ARENA__INTERNAL_RTYPE NODE_DATA_TYPE *arena_do_get(struct arena *a, size_t pos)
{
	struct node *t;
	size_t i;

	for (i = 0, t = a->node; t != NULL; t = t->next, i++)
		if (i == pos) return (t->data);

	return (NULL);
}

ARENA__INTERNAL_RTYPE void arena_do_reset(struct arena *a)
{
	a->noffset = 0;
}

ARENA__INTERNAL_RTYPE void arena_do_free(struct arena *a)
{
        struct node *t, *f;

        t = a->node;
	while (t != NULL) {
		f = t;
		t = t->next;
		free(f);
	}
}
#endif /* ARENA_IMPL */
#endif /* ARENA_H */
