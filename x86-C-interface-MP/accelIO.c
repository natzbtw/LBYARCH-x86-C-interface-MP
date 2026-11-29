#include <stdio.h>
#include <stdlib.h>

extern void accelFunc(int rowCount, float* matrix, int* results);

int main() {

	int rowCount;

	printf("Matrix row count: ");
	scanf_s("%d", &rowCount);

	float (*matrix)[3] = malloc(rowCount * sizeof(*matrix));
	int* results = malloc(rowCount * sizeof(int));

	for (int i = 0; i < rowCount; i++) {
		printf("Row %d: ", i + 1);
		scanf_s("%f,%f,%f", &matrix[i][0], &matrix[i][1], &matrix[i][2]);
	}

	accelFunc(rowCount, matrix, results);

	printf("\nOutput:\n");

	for (int i = 0; i < rowCount; i++) {
		printf("%d\n", results[i]);
	}

	return 0;
}