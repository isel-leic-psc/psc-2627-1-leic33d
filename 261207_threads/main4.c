#include <stdio.h>
#include <threads.h>
#include <stdatomic.h>

static mtx_t busy;

static int my_func_thread(void *)
{
	while (true) {
		mtx_lock(&busy);
		printf("Thread ");
		printf("running\n");
		mtx_unlock(&busy);
	}
}

int main()
{
	thrd_t my_thread;
	
	mtx_init(&busy, mtx_plain);
	 
	thrd_create(&my_thread, my_func_thread, nullptr);
	
	while (true) {
		mtx_lock(&busy);
		printf("Main ");
		printf("running\n");
		mtx_unlock(&busy);
	}
}
