#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

extern void accelFunc(int rowCount, float matrix[][3], int results[]);

static int runInteractive(void) {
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

static int runCheck(void) {
	float matrix[][3] = {
		{0.0f, 72.0f, 5.0f},
		{36.0f, 72.0f, 2.0f},
		{72.0f, 0.0f, 4.0f},
		{36.0f, 36.0f, 5.0f},
		{0.0f, 9.0f, 1.0f},   /* +2.5 rounds to +2. */
		{0.0f, 27.0f, 5.0f},  /* +1.5 rounds to +2. */
		{9.0f, 0.0f, 1.0f},   /* -2.5 rounds to -2. */
		{18.0f, 0.0f, 10.0f}, /* -0.5 rounds to 0. */
	};
	const int expected[] = {4, 5, -5, 0, 2, 2, -2, 0};
	enum { rowCount = sizeof(matrix) / sizeof(matrix[0]), guardValue = 0x5A5A5A5A };
	int results[rowCount + 1];

	for (int i = 0; i < rowCount; i++) {
		results[i] = INT_MIN;
	}
	results[rowCount] = guardValue;
	accelFunc(rowCount, matrix, results);

	puts("Correctness check (acceleration in m/s^2)");
	printf("%3s %12s %12s %9s %8s %8s  %s\n",
		"Row", "Initial km/h", "Final km/h", "Seconds", "Expected", "ASM", "Result");

	int matches = 0;
	for (int i = 0; i < rowCount; i++) {
		int match = results[i] == expected[i];
		matches += match;
		printf("%3d %12.1f %12.1f %9.1f %8d %8d  %s\n",
			i + 1, matrix[i][0], matrix[i][1], matrix[i][2], expected[i], results[i],
			match ? "PASS" : "FAIL");
	}

	int guardIntact = results[rowCount] == guardValue;
	printf("\n%d/%d cases matched | Output buffer boundary: %s\n",
		matches, rowCount, guardIntact ? "PASS" : "FAIL");
	return matches == rowCount && guardIntact ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int referenceAcceleration(const float row[3]) {
	const float deltaKmh = row[1] - row[0];
	const float deltaMps = deltaKmh * 1000.0f / 3600.0f;
	/* Match CVTSS2SI under the default round-to-nearest, ties-to-even mode. */
	return (int)nearbyintf(deltaMps / row[2]);
}

static int runBenchmark(void) {
	enum { maxRows = 10000, runs = 30, seed = 304 };
	const int sizes[] = {10, 100, 1000, maxRows};
	float matrix[maxRows][3];
	int results[maxRows];
	int expected[maxRows];
	LARGE_INTEGER frequency;

	if (!QueryPerformanceFrequency(&frequency)) {
		fputs("Could not initialize the performance counter.\n", stderr);
		return EXIT_FAILURE;
	}
	const double microsecondsPerTick = 1000000.0 / (double)frequency.QuadPart;

	srand(seed);
	for (int i = 0; i < maxRows; i++) {
		matrix[i][0] = (rand() % 1801) / 10.0f;
		matrix[i][1] = (rand() % 1801) / 10.0f;
		matrix[i][2] = 1.0f + (rand() % 291) / 10.0f;
		expected[i] = referenceAcceleration(matrix[i]);
	}

	printf("Assembly-only benchmark | %d runs per size | seed %d\n", runs, seed);
	printf("%8s %6s %16s %13s  %s\n", "Rows", "Runs", "Mean (us/call)", "Mismatches", "Result");

	int status = EXIT_SUCCESS;
	for (size_t size = 0; size < sizeof(sizes) / sizeof(sizes[0]); size++) {
		const int rowCount = sizes[size];
		LONGLONG totalTicks = 0;
		int mismatches = 0;

		for (int run = 0; run < runs; run++) {
			/* Make a skipped store observable even when reusing the output array. */
			for (int i = 0; i < rowCount; i++) {
				results[i] = INT_MIN;
			}

			LARGE_INTEGER start, end;
			QueryPerformanceCounter(&start);
			accelFunc(rowCount, matrix, results);
			QueryPerformanceCounter(&end);
			totalTicks += end.QuadPart - start.QuadPart;

			for (int i = 0; i < rowCount; i++) {
				mismatches += results[i] != expected[i];
			}
		}

		const double meanMicroseconds = (double)totalTicks * microsecondsPerTick / runs;
		printf("%8d %6d %16.3f %13d  %s\n",
			rowCount, runs, meanMicroseconds, mismatches, mismatches == 0 ? "PASS" : "FAIL");
		if (mismatches != 0) {
			status = EXIT_FAILURE;
		}
	}

	return status;
}

int main(int argc, char *argv[]) {
	if (argc == 1) {
		return runInteractive();
	}
	if (argc == 2 && strcmp(argv[1], "--check") == 0) {
		return runCheck();
	}
	if (argc == 2 && strcmp(argv[1], "--benchmark") == 0) {
		return runBenchmark();
	}

	fputs("Usage: accel [--check | --benchmark]\n", stderr);
	return EXIT_FAILURE;
}
