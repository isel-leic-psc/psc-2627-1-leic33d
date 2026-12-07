#include <stdio.h>
#include <threads.h>
#include <stdatomic.h>

atomic_bool busy = false;

int my_func_thread(void *)
{
	while (true) {
		
		while (atomic_exchange(&busy, true))
			;
		printf("Thread ");
		printf("running\n");
		atomic_store(&busy, false);
	}
}

int main()
{
	thrd_t my_thread;
	 
	thrd_create(&my_thread, my_func_thread, nullptr);

	while (true) {
		while (atomic_exchange(&busy, true))
			;
		printf("Main ");
		printf("running\n");
		atomic_store(&busy, false);
	}
}
