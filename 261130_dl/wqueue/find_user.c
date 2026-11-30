#include <stdio.h>
#include <string.h>
#include "user.h"

extern struct user queue;

void command_function(char *name)
{
	for (struct user *p = queue.next; p != &queue; p = p->next) {
		if (strcmp(name, p->name) == 0) {
			printf("%s encontra-se na fila\n", name);
			return;
		}
	}
	printf("%s não se encontra na fila\n", name);
}

char command_letter = 'f';

char *command_description = "        - Verificar se determinado utente está na fila";
