#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define N_MAX 100
#define ITER_MAX 100000

void clearInputBuffer() {
	char c;
	while ((c = getchar()) != '\n' && c != EOF);
}

int readDouble(double* value) {
	char buf[100], * p, * end;
	int k;
	char bad;

	if (fgets(buf, sizeof(buf), stdin) == NULL) exit(0);
	k = (int)strlen(buf);
	if (k > 0 && buf[k - 1] == '\n') {
		buf[k - 1] = '\0';
	}
	else {
		clearInputBuffer();
		printf("Input is too long\n");
		return 0;
	}

	bad = 0;
	for (p = buf; *p != '\0'; p++)
		if (!((*p >= '0' && *p <= '9') || *p == '+' || *p == '-' || *p == '.' ||
			*p == 'e' || *p == 'E' || *p == ' ' || *p == '\t'))
			bad = 1;
	if (bad) {
		printf("Invalid number, use digits and a dot\n");
		return 0;
	}

	*value = strtod(buf, &end);
	if (end == buf) {
		printf("Invalid number, use digits and a dot\n");
		return 0;
	}
	while (*end == ' ' || *end == '\t') end++;
	if (*end != '\0') {
		printf("Invalid number, use digits and a dot\n");
		return 0;
	}
	if (*value > 1e300 || *value < -1e300) {
		printf("Number is out of range\n");
		return 0;
	}
	return 1;
}

void freeMemory(double** a, double* b, double* x, double* xp, int rows) {
	int i;
	for (i = 0; i < rows; i++) free(a[i]);
	if (xp != NULL) free(xp);
	if (x != NULL) free(x);
	if (b != NULL) free(b);
	if (a != NULL) free(a);
}

void slar() {
	double** a, * b, * x, * xp;
	double v, eps, sum, delta, prop;
	char err, ok;
	int i, j, n, iter, rows;

	printf("A program for solving SLAR\n");

	do {
		err = 0;
		printf("Enter the size of the system (2-%d): ", N_MAX);
		if (!readDouble(&v)) {
			err = 1;
			continue;
		}
		if (v < 2) {
			err = 1;
			printf("A system must contain at least 2 equations\n");
		}
		else if (v > N_MAX || (int)v != v) {
			err = 1;
			printf("Size must be an integer from 2 to %d\n", N_MAX);
		}
	} while (err != 0);
	n = (int)v;

	do {
		err = 0;
		printf("epsilon=");
		if (!readDouble(&eps)) {
			err = 1;
			continue;
		}
		if (eps <= 0) {
			err = 1;
			printf("epsilon must be greater than zero\n");
		}
	} while (err != 0);

	a = NULL;
	b = NULL;
	x = NULL;
	xp = NULL;
	rows = 0;

	a = (double**)calloc(n, sizeof(double*));
	ok = (a != NULL);
	if (ok) {
		b = (double*)calloc(n, sizeof(double));
		ok = (b != NULL);
	}
	if (ok) {
		x = (double*)calloc(n, sizeof(double));
		ok = (x != NULL);
	}
	if (ok) {
		xp = (double*)calloc(n, sizeof(double));
		ok = (xp != NULL);
	}
	for (i = 0; i < n && ok; i++) {
		a[i] = (double*)calloc(n, sizeof(double));
		if (a[i] == NULL) ok = 0;
		else rows++;
	}

	if (!ok) {
		freeMemory(a, b, x, xp, rows);
		printf("Not enough memory\n");
	}
	else {
		printf("Enter the coefficients and the free member of each equation:\n");
		for (i = 0; i < n; i++) {
			char row_valid;
			do {
				row_valid = 1;
				double sum_row = 0.0;

				for (j = 0; j < n; j++) {
					do {
						err = 0;
						printf("A%d%d: ", i + 1, j + 1);
						if (!readDouble(&a[i][j])) {
							err = 1;
						}
					} while (err != 0);
				}

				for (j = 0; j < n; j++) {
					if (i != j) {
						sum_row += fabs(a[i][j]);
					}
				}

				if (fabs(a[i][i]) <= sum_row) {
					printf("\nError: Element A%d%d (%f) must be strictly greater in absolute value than the sum of other elements in the row (%f).\n", i + 1, i + 1, a[i][i], sum_row);
					printf("Please enter the coefficients for equation %d again.\n\n", i + 1);
					row_valid = 0;
				}
			} while (row_valid == 0);

			do {
				printf("B%d: ", i + 1);
			} while (readDouble(&b[i]) == 0);
			printf("\n");
		}

		for (i = 0; i < n; i++) xp[i] = b[i] / a[i][i];

		iter = 0;
		do {
			prop = 0;
			for (i = 0; i < n; i++) {
				sum = 0;
				for (j = 0; j < n; j++)
					if (j != i) sum += a[i][j] * xp[j];
				x[i] = (b[i] - sum) / a[i][i];
				delta = fabs(x[i] - xp[i]);
				if (!(delta <= prop)) prop = delta;
			}
			for (i = 0; i < n; i++) xp[i] = x[i];
			iter++;
		} while (!(prop < eps) && isfinite(prop) && iter < ITER_MAX);

		if (!(prop < eps)) {
			printf("The method doesn't converge\n");
		}
		else {
			printf("Result (iterations: %d):\n", iter);
			for (i = 0; i < n; i++) printf("x%d = %f\n", i + 1, x[i]);
		}

		freeMemory(a, b, x, xp, rows);
	}
}

int main() {
	char ex;
	do {
		slar();
		printf("\nPress ESC to close program\n");
		ex = _getch();
	} while (ex != 27);
	return 0;
}