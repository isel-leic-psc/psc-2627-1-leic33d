#include <stdio.h>
#include <threads.h>

bool busy = false;

int my_func_thread(void *)
{
	while (true) {
		
		while (busy)
			;
		busy = true;
		printf("Thread ");
		printf("running\n");
		busy = false;
	}
}

int main()
{
	thrd_t my_thread;
	 
	thrd_create(&my_thread, my_func_thread, nullptr);

	while (true) {
		while (busy)
			;
		busy = true;		
		printf("Main ");
		printf("running\n");
		busy = false;
	}
}
