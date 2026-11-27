#include <stdio.h>
#include <stdlib.h>

extern int accelFunc(float* matrix);

int main() {

	int rowCount;

	printf("Matrix row count: ");
	scanf_s("%d", &rowCount);

	float (*matrix)[3] = malloc(rowCount * sizeof(*matrix));

	for (int i = 0; i < rowCount; i++) {
		printf("Row %d: ", i+1);
		scanf_s("%f,%f,%f", &matrix[i][0], &matrix[i][1], &matrix[i][2]);
	}

	printf("\nOutput:\n");
	int accelVal;

	for (int i = 0; i < rowCount; i++) {
		accelVal = accelFunc(matrix[i]);
		printf("%d\n", accelVal);
	}

	return 0;
}