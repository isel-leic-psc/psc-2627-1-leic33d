#include <stdlib.h>

typedef struct list_node {
	struct list_node *link;
	void *data;
} Lnode;

Lnode *list_copy_deep(Lnode *list, void *(*copy)(void *))
{
	Lnode *new_list = nullptr;
	Lnode *last = nullptr;
	for (Lnode *ptr = list; ptr != nullptr; ptr = ptr->link) {
		Lnode *new = malloc(sizeof *new);
		new->data = copy(ptr->data);
		new->link = nullptr;
		if (last != nullptr)
			last->link = new;
		else
			new_list = new;

		last = new;
	}
	return new_list;
}


void list_free_deep(Lnode *list, void (*pfree)(void *))
{
	Lnode *next = nullptr;
	for (Lnode *ptr = list; ptr != nullptr; ptr = next) {
		next = ptr->link;
		pfree(ptr->data);
		free(ptr);
	}
}
