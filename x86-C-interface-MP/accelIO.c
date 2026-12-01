#include <stdio.h>
#include <stdlib.h>

extern void accelFunc(int rowCount, float matrix[][3], int results[]);

int main() {

	int rowCount;

	printf("Matrix row count: ");
	while (scanf_s("%d", &rowCount) != 1 || rowCount <= 0) {
		printf("ERROR: Row count must not be empty and be > 0.\n");
		printf("Matrix row count: ");
	}

	float (*matrix)[3] = malloc(rowCount * sizeof(*matrix));
	int* results = malloc(rowCount * sizeof(int));

	for (int i = 0; i < rowCount; i++) {
		printf("Row %d: ", i+1);
		while (scanf_s("%f,%f,%f", &matrix[i][0], &matrix[i][1], &matrix[i][2]) != 3 ||
			!(matrix[i][2] > 0.0f)) {
			printf("ERROR: Insufficient inputs or invalid (negative) time.\n");
			printf("Row %d: ", i+1);
		}
	}

	accelFunc(rowCount, matrix, results);

	printf("\nOutput:\n");

	for (int i = 0; i < rowCount; i++) {
		printf("%d\n", results[i]);
	}

	return 0;
}