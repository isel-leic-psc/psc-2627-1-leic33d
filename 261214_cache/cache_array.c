#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

unsigned int get_time() {
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ts.tv_sec * 1000 + (ts.tv_nsec / 1000000);
}

#define ARRAY_SIZE(a) (sizeof(a) / sizeof(a[0]))

long array[1024 * 1024 * 10];

int main() {

	long sum = 0;
	unsigned int initial = get_time();
	for (int i = 0; i < ARRAY_SIZE(array); ++i)
		sum += array[i];
	printf("Time elapsed = %d\n", get_time() - initial);

	initial = get_time();
	for (int i = 0; i < ARRAY_SIZE(array); ++i)
		sum += array[i];
	printf("Time elapsed = %d\n", get_time() - initial);

	initial = get_time();
	for (int i = 0; i < ARRAY_SIZE(array); ++i)
		sum += array[i];
	printf("Time elapsed = %d\n", get_time() - initial);
	
	getchar();
	return sum;
}


