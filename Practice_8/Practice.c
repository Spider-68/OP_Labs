#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

#define MAX_INPUT_VAL 1e9
#define MIN_POS_VAL 1e-12
#define MAX_TABLE_ROWS 10000
#define PI 3.14159265358979323846

typedef struct {
	double re;
	double im;
} complex;

void clearInputBuffer() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

char readLine(char* buf, short size) {
	short k;
	if (fgets(buf, size, stdin) == NULL) exit(0);
	k = (short)strlen(buf);
	if (k > 0 && buf[k - 1] == '\n') { buf[k - 1] = '\0'; return 1; }
	if (feof(stdin)) return 1;
	clearInputBuffer();
	printf("Error: Input is too long (max %d characters).\n", size - 2);
	return 0;
}

char readChoice(char lo, char hi, char* out) {
	char buf[100], * p, * end, * trimEnd;
	long val;

	if (!readLine(buf, (short)sizeof(buf))) return 0;

	p = buf;
	while (*p == ' ' || *p == '\t') p++;

	if (*p == '\0') {
		printf("Error: Invalid choice ''. Please enter a number from %d to %d.\n", lo, hi);
		return 0;
	}

	trimEnd = p + strlen(p) - 1;
	while (trimEnd > p && (*trimEnd == ' ' || *trimEnd == '\t')) {
		*trimEnd = '\0';
		trimEnd--;
	}

	val = strtol(p, &end, 10);

	if (*end != '\0' || val < lo || val > hi) {
		printf("Error: Invalid choice '%s'. Please enter a number from %d to %d.\n", p, lo, hi);
		return 0;
	}

	*out = (char)val;
	return 1;
}

char parsePositiveDouble(const char* buf, double* value) {
	char cleanBuf[100];
	const char* p;
	char* end;
	short i = 0;

	for (p = buf; *p != '\0'; p++) {
		char c = *p;
		if (c == ',') c = '.';
		if (!((c >= '0' && c <= '9') || c == '+' || c == '-' || c == '.' ||
			c == 'e' || c == 'E' || c == ' ' || c == '\t')) {
			printf("Error: Invalid character '%c'. Enter a positive number.\n", *p);
			return 0;
		}
		cleanBuf[i++] = c;
	}
	cleanBuf[i] = '\0';

	*value = strtod(cleanBuf, &end);
	if (end == cleanBuf) {
		printf("Error: Invalid input. Enter a positive number (e.g., 10, 2.5 or 1e-2).\n");
		return 0;
	}
	while (*end == ' ' || *end == '\t') end++;
	if (*end != '\0') {
		printf("Error: Extra characters after number.\n");
		return 0;
	}
	if (isnan(*value) || isinf(*value)) {
		printf("Error: Number is out of double range.\n");
		return 0;
	}
	if (*value <= 0.0) {
		printf("Error: Value must be strictly greater than 0.\n");
		return 0;
	}
	if (*value < MIN_POS_VAL || *value > MAX_INPUT_VAL) {
		printf("Error: Value must be in safe range [1e-12, 1e9] to prevent overflow.\n");
		return 0;
	}
	return 1;
}

char readPositiveDouble(const char* prompt, double* value) {
	char buf[100];
	while (1) {
		printf("%s", prompt);
		if (!readLine(buf, (short)sizeof(buf))) continue;
		if (parsePositiveDouble(buf, value)) return 1;
	}
}

complex divComplex(complex num, complex den, char* ok) {
	complex res = { 0.0, 0.0 };
	double denom = den.re * den.re + den.im * den.im;

	if (denom <= 0.0 || isnan(denom) || isinf(denom)) {
		*ok = 0;
		return res;
	}

	res.re = (num.re * den.re + num.im * den.im) / denom;
	res.im = (num.im * den.re - num.re * den.im) / denom;

	if (isnan(res.re) || isinf(res.re) || isnan(res.im) || isinf(res.im)) {
		*ok = 0;
		return res;
	}

	*ok = 1;
	return res;
}

void printComplex(complex z) {
	if (z.im < 0.0) {
		printf("%.6e - i * %.6e", z.re, fabs(z.im));
	}
	else {
		printf("%.6e + i * %.6e", z.re, z.im);
	}
}

complex calcImpedance(char circuit, double w, double L, double C, double R1, double R2, char* ok) {
	complex num, den;
	double xDiff = w * L - 1.0 / (w * C);

	switch (circuit) {
	case 1:
		num.re = L / C;
		num.im = -R1 / (w * C);
		den.re = R1;
		den.im = xDiff;
		break;
	case 2:
		num.re = L / C;
		num.im = R1 / (w * C);
		den.re = R1;
		den.im = xDiff;
		break;
	case 3:
		num.re = R1 * R2;
		num.im = R1 * xDiff;
		den.re = R1 + R2;
		den.im = xDiff;
		break;
	case 4:
	default:
		num.re = R1 * R2 + L / C;
		num.im = w * L * R1 - R2 / (w * C);
		den.re = R1 + R2;
		den.im = xDiff;
		break;
	}

	return divComplex(num, den, ok);
}

void runCircuitCalculation() {
	char circuit, ok;
	double L, C, R1, R2 = 0.0;
	double fmin, fmax, df, f, w, f0;
	long stepsCount, step;
	complex z;

	printf("Available circuits:\n");
	printf("  1. Parallel: (R + L) || C\n");
	printf("  2. Parallel: (R + C) || L\n");
	printf("  3. Series-parallel: R1 || (R2 + C + L)\n");
	printf("  4. Series-parallel: (R1 + C) || (R2 + L)\n");

	do {
		printf("Select the circuit {1, 2, 3, 4}: ");
	} while (!readChoice(1, 4, &circuit));

	readPositiveDouble("Enter L (mHn): ", &L);
	readPositiveDouble("Enter C (mcF): ", &C);

	if (circuit == 1 || circuit == 2) {
		readPositiveDouble("Enter R (Ohm): ", &R1);
	}
	else {
		readPositiveDouble("Enter R1 (Ohm): ", &R1);
		readPositiveDouble("Enter R2 (Ohm): ", &R2);
	}

	readPositiveDouble("Enter f_min (Hz): ", &fmin);

	while (1) {
		readPositiveDouble("Enter f_max (Hz): ", &fmax);
		if (fmin <= fmax) break;
		printf("Error: f_max must be greater than or equal to f_min (%g).\n", fmin);
	}

	while (1) {
		readPositiveDouble("Enter step df (Hz): ", &df);
		if (fmax > fmin && df > (fmax - fmin)) {
			printf("Error: Step df cannot exceed interval length (f_max - f_min = %g).\n", fmax - fmin);
			continue;
		}
		stepsCount = (fmax == fmin) ? 0 : (long)floor((fmax - fmin) / df + 1e-9);
		if (stepsCount > MAX_TABLE_ROWS) {
			printf("Error: Step df is too small (would generate %ld rows, max allowed is %d).\n",
				stepsCount + 1, MAX_TABLE_ROWS);
			continue;
		}
		break;
	}

	f0 = 1.0 / (2.0 * PI * sqrt(L * C));
	printf("\nResonant frequency f0 = %.6f\n\n", f0);

	printf("---------------------------------------------------------\n");
	printf("      f (Hz)      |              Z (Ohm)\n");
	printf("---------------------------------------------------------\n");

	for (step = 0; step <= stepsCount; step++) {
		f = fmin + step * df;
		if (f > fmax) f = fmax;
		w = 2.0 * PI * f;

		z = calcImpedance(circuit, w, L, C, R1, R2, &ok);
		printf(" %16.6f | ", f);
		if (ok) {
			printComplex(z);
		}
		else {
			printf("Undefined (division by zero or overflow)");
		}
		printf("\n");
	}
	printf("---------------------------------------------------------\n");
}

int main() {
	char ex;
	do {
		runCircuitCalculation();
		printf("\nPress ESC to close program, or enter key to repeat...\n");
		ex = (char)_getch();
		printf("\n");
	} while (ex != 27);
	return 0;
}