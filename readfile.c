#include "readfile.h"
#include <stdio.h>
#include <stdlib.h>

extern int *A; /* Global array to store numbers from file */

int read_file(const char* filename) {
	FILE *file;
	int temp;
	int count = 0;
	int i;
	
	file = fopen(filename, "r");
	if (!file) {
		printf("Error: Cannot open file %s\n", filename);
		return -1;
	}
	
	/* First pass: count the numbers in the file */
	while (fscanf(file, "%d", &temp) == 1) {
		count++;
	}
	
	if (count == 0) {
		printf("Error: File should contain integers and cannot be empty\n");
		fclose(file);
		return -1;
	}
	else if (count > 200) {
		printf("Error: Only up to 200 integers are allowed in the file.\n");
		fclose(file);
		return -1;
	}
	
	/* Allocate memory for the array */
	A = (int*)malloc(count * sizeof(int));
	if (!A) {
		printf("Error: Memory allocation failed\n");
		fclose(file);
		return -1;
	}
	
	/* Second pass: read numbers into the array */
	rewind(file);
	for (i = 0; i < count; i++) {
		fscanf(file, "%d", &A[i]);
	}
	
	fclose(file);
	return count;
}
