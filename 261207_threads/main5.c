#include <stdio.h>
#include <threads.h>
#include <stdatomic.h>
#include <string.h>

static mtx_t busy;

static atomic_bool running = true;

static int my_func_thread(void *)
{
	while (running) {
		mtx_lock(&busy);
		printf("Thread ");
		printf("running\n");
		mtx_unlock(&busy);
	}
	return 22;
}

/*
 *  Este programa está incorreto.
 *  fgets faz eco no terminal em concorrência com a thread.
 */
 
int main()
{
	thrd_t my_thread;
	 
	thrd_create(&my_thread, my_func_thread, nullptr);

	mtx_init(&busy, mtx_plain);
	
	char line[100];
	do {
		fgets(line, sizeof line, stdin);
		if (strncmp(line, "quit", 4) == 0) {
			atomic_store(&running, false);
			break;
		}
		mtx_lock(&busy);
		printf("Line: ");
		printf("%s\n", line);
		mtx_unlock(&busy);
	} while (true);
	int result;
	thrd_join(my_thread, &result);
	printf("Result = %d\n", result);
}
