#include <stdio.h>
#include <threads.h>
#include <stdatomic.h>

atomic_bool busy = false;

static void lock(atomic_bool *flag)
{
	while (atomic_exchange(flag, true))
		;
}

static void unlock(atomic_bool *flag)
{
	atomic_store(flag, false);
}

int my_func_thread(void *)
{
	while (true) {
		lock(&busy);
		printf("Thread ");
		printf("running\n");
		unlock(&busy);
	}
}

int main()
{
	thrd_t my_thread;
	 
	thrd_create(&my_thread, my_func_thread, nullptr);

	while (true) {
		lock(&busy);
		printf("Main ");
		printf("running\n");
		unlock(&busy);
	}
}
