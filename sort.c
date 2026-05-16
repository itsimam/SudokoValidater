#include "sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

/* Global variables initialization */
int *A = NULL;
int n = 0;
int swap_count = 0;
int repetition = 0;
int t1_swaps = 0;
int t2_swaps = 0;
int t1_reps = 0;
int t2_reps = 0;

/* Thread synchronization flags */
int t1_made_swap = 0;
int t2_made_swap = 0;
int t1_done = 0;
int t2_done = 0;
int should_terminate = 0;

/* Synchronization primitives */
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t t1_can_start = PTHREAD_COND_INITIALIZER;
pthread_cond_t t2_can_start = PTHREAD_COND_INITIALIZER;
pthread_cond_t main_can_proceed = PTHREAD_COND_INITIALIZER;

/* Thread identifiers */
pthread_t t1_id, t2_id;

void* sort(void* arg) {
	int thread_id = *((int*)arg);
	int local_swaps = 0;
	int local_reps = 0;
	int current_swaps;
	int i;
	int idx1, idx2;
	int temp;
	
	while (1) {
		pthread_mutex_lock(&mutex);
		
		/* Wait for turn based on thread ID */
		if (thread_id == 1) {
			while (!t2_done && repetition > 0) {
				pthread_cond_wait(&t1_can_start, &mutex);
			}
		} else {
			while (!t1_done) {
				pthread_cond_wait(&t2_can_start, &mutex);
			}
		}
		
		/* Check termination condition */
		if (should_terminate) {
			pthread_mutex_unlock(&mutex);
			break;
		}
		
		current_swaps = 0;
		
		if (thread_id == 1) {
			/* T1 performs even-odd comparisons */
			for (i = 0; i <= (n-1)/2; i++) {
				idx1 = 2 * i;
				idx2 = 2 * i + 1;
				
				if (idx2 < n && A[idx1] > A[idx2]) {
					temp = A[idx1];
					A[idx1] = A[idx2];
					A[idx2] = temp;
					current_swaps++;
				}
			}
			
			/* Update T1 status and counters */
			t1_made_swap = (current_swaps > 0);
			t1_swaps += current_swaps;
			swap_count += current_swaps;
			repetition++;
			t1_reps++;
			t1_done = 1;
			t2_done = 0;
			
			/* Signal T2 to proceed */
			pthread_cond_signal(&t2_can_start);
			
		} else {
			/* T2 performs odd-even comparisons */
			for (i = 1; i <= (n-1)/2; i++) {
				idx1 = 2 * i - 1;
				idx2 = 2 * i;
				
				if (idx2 < n && A[idx1] > A[idx2]) {
					temp = A[idx1];
					A[idx1] = A[idx2];
					A[idx2] = temp;
					current_swaps++;
				}
			}
			
			/* Update T2 status and counters */
			t2_made_swap = (current_swaps > 0);
			t2_swaps += current_swaps;
			swap_count += current_swaps;
			repetition++;
			t2_reps++;
			t2_done = 1;
			
			/* Check termination condition */
			if (!t1_made_swap && !t2_made_swap) {
				should_terminate = 1;
				pthread_cond_signal(&t1_can_start);
				pthread_cond_signal(&main_can_proceed);
			} else {
				t1_done = 0;
				pthread_cond_signal(&t1_can_start);
			}
		}
		
		local_swaps += current_swaps;
		local_reps++;
		
		pthread_mutex_unlock(&mutex);
	}
	
	/* Print thread statistics */
	if (thread_id == 1) {
		printf("Thread T1 - %lu: total number of swaps = %d and repetitions = %d\n", 
			   (unsigned long)pthread_self(), t1_swaps, t1_reps);
	} else {
		printf("Thread T2 - %lu: total number of swaps = %d and repetitions = %d\n", 
			   (unsigned long)pthread_self(), t2_swaps, t2_reps);
	}
	
	return NULL;
}
