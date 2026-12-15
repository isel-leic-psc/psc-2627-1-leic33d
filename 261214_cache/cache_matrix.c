#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

unsigned int get_time() {
	struct timespec ts;
	clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts);
	return ts.tv_sec * 1000 + (ts.tv_nsec / 1000000);
}

#define ROWS	1024 * 10
#define COLS	1024 * 100

int matrix[ROWS][COLS];

int sum_rows() {
	int sum = 0;
	for (size_t row = 0; row < ROWS; row++)
		for (size_t col = 0; col < COLS; col++)
			sum += matrix[row][col];
	return sum;
}

int sum_cols() {
	int sum = 0;
	for (size_t col = 0; col < COLS; col++)
		for (size_t row = 0; row < ROWS; row++)
			sum += matrix[row][col];
	return sum;
}


int main() {
	int sum;
	unsigned int initial = get_time();
	for (int i = 0; i < 10; ++i)
		sum = sum_rows();
	printf("Sum by rows, time elapsed = %d\n", get_time() - initial);
	
	initial = get_time();
	for (int i = 0; i < 10; ++i)
		sum = sum_cols();
	printf("Sum by columns, time elapsed = %d\n", get_time() - initial);
	return sum;
}
