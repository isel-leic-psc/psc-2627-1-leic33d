#include <stdlib.h>

#include "user.h"

/* remover o elemento à cabeça da lista
*/

extern struct user queue;

void command_function(char *)
{
	if (queue.next == &queue)
		return;
	struct user *ref = queue.next;
	ref->prev->next = ref->next;
	ref->next->prev = ref->prev;
	free(ref->name);
	free(ref);
}


char command_letter = 'x';

char *command_description = "Eliminar o utente mais recente";
 
