#include <stdio.h>
#include <stdlib.h>

extern void accelFunc(int rowCount, float matrix[][3], int results[]);

int main(void) {
	int rowCount;

	printf("Matrix row count: ");
	if (scanf_s("%d", &rowCount) != 1 || rowCount <= 0) {
		fputs("Enter a positive row count.\n", stderr);
		return EXIT_FAILURE;
	}

	float (*matrix)[3] = malloc(rowCount * sizeof(*matrix));
	int *results = malloc(rowCount * sizeof(*results));
	int status = EXIT_FAILURE;

	if (matrix == NULL || results == NULL) {
		fputs("Could not allocate the input and output arrays.\n", stderr);
		goto cleanup;
	}

	for (int i = 0; i < rowCount; i++) {
		printf("Row %d: ", i + 1);
		if (scanf_s("%f,%f,%f", &matrix[i][0], &matrix[i][1], &matrix[i][2]) != 3 ||
			!(matrix[i][2] > 0.0f)) {
			fputs("Enter initial velocity, final velocity, and positive elapsed time.\n", stderr);
			goto cleanup;
		}
	}

	accelFunc(rowCount, matrix, results);

	printf("\nOutput:\n");
	for (int i = 0; i < rowCount; i++) {
		printf("%d\n", results[i]);
	}
	status = EXIT_SUCCESS;

cleanup:
	free(results);
	free(matrix);
	return status;
}
