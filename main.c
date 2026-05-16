#include "sort.h"
#include "readfile.h"
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int main(int argc, char* argv[]) {
        int t1_arg = 1;
	int t2_arg = 2;
	int i;

	if (argc != 2) {
		printf("Usage: %s <filename>\n", argv[0]);
		return 1;
	}
	
	n = read_file(argv[1]);
	if (n < 0) {
		return 1;
	}

	printf("Original array: ");
	for (i = 0; i < n; i++) {
		printf("%d ", A[i]);
	}
	printf("\n\n");

	if (pthread_create(&t1_id, NULL, sort, (void*)&t1_arg) != 0) {
		printf("Error creating T1\n");
		free(A);
		return 1;
	}

	if (pthread_create(&t2_id, NULL, sort, (void*)&t2_arg) != 0) {
		printf("Error creating T2\n");
		free(A);
		return 1;
	}

	pthread_mutex_lock(&mutex);
	while (!should_terminate) {
		pthread_cond_wait(&main_can_proceed, &mutex);
	}
	pthread_mutex_unlock(&mutex);

	pthread_join(t1_id, NULL);
	pthread_join(t2_id, NULL);

	printf("\nSorted array: ");
	for (i = 0; i < n; i++) {
		printf("%d ", A[i]);
	}
	printf("\n");

	printf("\nTotal number of swaps to sort array A = %d\n", swap_count);
	printf("Total number of repetitions = %d\n", repetition);

	free(A);
	pthread_mutex_destroy(&mutex);
	pthread_cond_destroy(&t1_can_start);
	pthread_cond_destroy(&t2_can_start);
	pthread_cond_destroy(&main_can_proceed);

	return 0;
}
