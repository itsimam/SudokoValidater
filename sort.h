#ifndef SORT_H
#define SORT_H

#include <pthread.h>

/* Global shared variables*/
extern int *A;					/* Array to be sorted */
extern int n;					/* Size of array */
extern int swap_count;			/* Total number of swaps */
extern int repetition;			/* Total number of repetitions */
extern int t1_swaps;			/* T1's individual swap count */
extern int t2_swaps;			/* T2's individual swap count */
extern int t1_reps;				/* T1's repetition count */
extern int t2_reps;				/* T2's repetition count */

/*Flags for thread synchronization*/
extern int t1_made_swap;	
extern int t2_made_swap;		
extern int t1_done;				
extern int t2_done;				
extern int should_terminate;

/*Synchronization primitives*/
extern pthread_mutex_t mutex;		
extern pthread_cond_t t1_can_start;	
extern pthread_cond_t t2_can_start;	
extern pthread_cond_t main_can_proceed;	

/* Thread identifiers */
extern pthread_t t1_id;			/* Thread 1 identifier */
extern pthread_t t2_id;			/* Thread 2 identifier */


int read_file(const char* filename);
void* sort(void* arg);

#endif 
