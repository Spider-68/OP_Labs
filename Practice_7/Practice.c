#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

#define ITER_MAX 200
#define ALPHA 1e-7
#define STEPS 1000
#define MAX_INPUT_VAL 1e9
#define MIN_INTERVAL 1e-9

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
	printf("Input is too long\n");
	return 0;
}

char parseNumber(const char* buf, double* value) {
	char cleanBuf[100];
	const char* p;
	char* end;
	short i = 0;

	for (p = buf; *p != '\0'; p++) {
		char c = *p;
		if (c == ',') c = '.';
		if (!((c >= '0' && c <= '9') || c == '+' || c == '-' || c == '.' ||
			c == 'e' || c == 'E' || c == ' ' || c == '\t')) {
			printf("Error: Invalid character '%c'. Use digits, dot/comma, or 'e'.\n", *p);
			return 0;
		}
		cleanBuf[i++] = c;
	}
	cleanBuf[i] = '\0';

	*value = strtod(cleanBuf, &end);
	if (end == cleanBuf) {
		printf("Error: Invalid input. Enter a number (e.g., 2, 0.5, 0,5 or 1e-3).\n");
		return 0;
	}
	while (*end == ' ' || *end == '\t') end++;
	if (*end != '\0') {
		printf("Error: Extra characters after number.\n");
		return 0;
	}
	if (isnan(*value) || isinf(*value) || fabs(*value) > MAX_INPUT_VAL) {
		printf("Error: Number out of safe range [-1e9, 1e9].\n");
		return 0;
	}
	return 1;
}

char readDouble(double* value) {
	char buf[100];
	if (!readLine(buf, (short)sizeof(buf))) return 0;
	return parseNumber(buf, value);
}

char readChoice(char lo, char hi, char* out) {
	char buf[100], * p, * end, * trimEnd;
	long val;

	if (!readLine(buf, (short)sizeof(buf))) return 0;

	p = buf;
	while (*p == ' ' || *p == '\t') p++;

	if (*p == '\0') {
		printf("Error: Invalid choice ''. Please enter %d or %d.\n", lo, hi);
		return 0;
	}

	trimEnd = p + strlen(p) - 1;
	while (trimEnd > p && (*trimEnd == ' ' || *trimEnd == '\t')) {
		*trimEnd = '\0';
		trimEnd--;
	}

	val = strtol(p, &end, 10);

	if (*end != '\0' || val < lo || val > hi) {
		printf("Error: Invalid choice '%s'. Please enter %d or %d.\n", p, lo, hi);
		return 0;
	}

	*out = (char)val;
	return 1;
}

char readEps(double* eps, double a, double b) {
	char buf[100], * p, isReal = 0;
	double v, maxAbs, minAllowedEps;
	int maxDecimals;

	if (!readLine(buf, (short)sizeof(buf))) return 0;
	if (!parseNumber(buf, &v)) return 0;

	for (p = buf; *p != '\0'; p++) {
		if (*p == '.' || *p == ',' || *p == 'e' || *p == 'E') isReal = 1;
	}

	maxAbs = fabs(a) > fabs(b) ? fabs(a) : fabs(b);
	if (maxAbs < 1.0) maxAbs = 1.0;

	maxDecimals = (int)floor(-log10(maxAbs * DBL_EPSILON));
	if (maxDecimals > 15) maxDecimals = 15;
	if (maxDecimals < 1) maxDecimals = 1;

	minAllowedEps = pow(10.0, -maxDecimals);

	if (!isReal) {
		if (v < 1 || v > maxDecimals || v != floor(v)) {
			printf("Error: Number of decimal places for this interval must be an integer from 1 to %d.\n", maxDecimals);
			return 0;
		}
		*eps = pow(10.0, -v);
	}
	else {
		if (v < minAllowedEps || v >= 1.0) {
			printf("Error: Precision for this interval must be in range [%.0e, 1).\n", minAllowedEps);
			return 0;
		}
		*eps = v;
	}

	if (*eps >= (b - a)) {
		printf("Error: Precision (eps) must be smaller than interval length (b - a = %g).\n", b - a);
		return 0;
	}

	return 1;
}

double fun1(double x, double y) {
	return cos(y / x) - 2.0 * sin(1.0 / x) + 1.0 / x;
}

double fun2(double x, double y) {
	return sin(log(x)) - cos(log(x)) + y * log(x);
}

char exists(double (*fpr)(double, double), char eq, double x, double y, double* v) {
	if (isnan(x) || isinf(x) || isnan(y) || isinf(y)) return 0;
	if (eq == 1 && fabs(x) < 1e-15) return 0;
	if (eq == 2 && x <= 1e-15) return 0;
	*v = fpr(x, y);
	return (char)(!isnan(*v) && !isinf(*v) && fabs(*v) <= DBL_MAX);
}

char bisection(double (*fpr)(double, double), char eq, double y, double a, double b, double eps, double* root) {
	double l = a, h = b, x = (a + b) / 2.0, fl, fx;
	short i = 0;
	if (!exists(fpr, eq, l, y, &fl) || !exists(fpr, eq, h, y, &fx)) return 0;
	if (fl == 0.0) { *root = l; return 1; }
	if (fx == 0.0) { *root = h; return 1; }
	if ((fl > 0) == (fx > 0)) return 0;

	while (fabs(h - l) > eps && i < ITER_MAX) {
		x = (l + h) / 2.0;
		if (x == l || x == h) break;
		if (!exists(fpr, eq, x, y, &fx)) return 0;
		if (fx == 0.0) { l = x; h = x; }
		else if ((fl > 0) == (fx > 0)) { l = x; fl = fx; }
		else h = x;
		i++;
	}
	*root = x;
	return (char)(i < ITER_MAX || fabs(h - l) <= eps);
}

char newton(double (*fpr)(double, double), char eq, double y, double a, double b, double eps, double* root) {
	double x = b, fx, fd, d, delta = 0.0, h;
	short i = 0;
	do {
		if (!exists(fpr, eq, x, y, &fx)) return 0;
		if (fabs(fx) == 0.0) { *root = x; return 1; }

		h = ALPHA * (fabs(x) > 1.0 ? fabs(x) : 1.0);
		if (!exists(fpr, eq, x + h, y, &fd)) return 0;

		d = (fd - fx) / h;
		if (fabs(d) < 1e-14 || isnan(d) || isinf(d)) return 0;

		delta = fx / d;
		x -= delta;
		i++;

		if (x < a || x > b || isnan(x) || isinf(x)) return 0;
	} while (fabs(delta) > eps && i < ITER_MAX);

	if (fabs(delta) > eps) return 0;
	*root = x;
	return 1;
}

void roots() {
	double (*fpr)(double, double);
	double a, b, y, eps, x1, x2, f1 = 0.0, f2, r = 0.0, t, last = 0.0;
	char eq, method, ok, have, digits, newtonFailed = 0;
	short i, found = 0;

	printf("A program for finding roots of nonlinear equations on an interval\n");

	printf("Choose the equation:\n1. cos(y / x) - 2 * sin(1 / x) + 1 / x = 0\n2. sin(ln(x)) - cos(ln(x)) + y * ln(x) = 0\n");
	do {
		printf("Equation number (1 or 2): ");
	} while (!readChoice(1, 2, &eq));
	fpr = (eq == 1) ? fun1 : fun2;

	printf("Choose the method:\n1) bisection method\n2) Newton's method\n");
	do {
		printf("Method number (1 or 2): ");
	} while (!readChoice(1, 2, &method));

	do {
		printf("a=");
		ok = readDouble(&a);
		if (ok) {
			if (eq == 1 && fabs(a) < 1e-15) {
				printf("Error: For equation 1, x cannot be 0 (division by zero). Enter another 'a'.\n");
				ok = 0;
			}
			else if (eq == 2 && a <= 1e-15) {
				printf("Error: For equation 2, x must be strictly greater than 0 (ln(x)). Enter another 'a'.\n");
				ok = 0;
			}
		}
	} while (!ok);

	do {
		printf("b=");
		ok = readDouble(&b);
		if (ok) {
			if (b <= a) {
				printf("Error: 'b' must be strictly greater than 'a' (%g).\n", a);
				ok = 0;
			}
			else if ((b - a) < MIN_INTERVAL) {
				printf("Error: Interval [a, b] is too narrow (minimum length is %g).\n", MIN_INTERVAL);
				ok = 0;
			}
			else if (eq == 1 && (fabs(b) < 1e-15 || (a < 0 && b > 0))) {
				printf("Error: Interval [a, b] cannot include 0 or end closer than 1e-15 to 0 for equation 1.\n");
				ok = 0;
			}
		}
	} while (!ok);

	do {
		printf("y=");
		ok = readDouble(&y);
		if (ok) {
			if (!exists(fpr, eq, a, y, &f1) || !exists(fpr, eq, b, y, &f2)) {
				printf("Error: Function overflows or is undefined at interval endpoints with this 'y'. Enter another 'y'.\n");
				ok = 0;
			}
		}
	} while (!ok);

	do {
		printf("e=");
	} while (!readEps(&eps, a, b));

	digits = (char)ceil(-log10(eps));
	if (digits < 6) digits = 6;
	if (digits > 15) digits = 15;

	x1 = a;
	have = exists(fpr, eq, a, y, &f1);

	for (i = 1; i <= STEPS; i++) {
		t = (double)i / STEPS;
		x2 = (i == STEPS) ? b : (eq == 1 ? 1.0 / ((1.0 - t) / a + t / b) : exp(log(a) + t * (log(b) - log(a))));
		if (!exists(fpr, eq, x2, y, &f2)) { have = 0; continue; }

		if (have && (f2 == 0.0 || (f1 > 0) != (f2 > 0))) {
			if (method == 1) {
				ok = bisection(fpr, eq, y, x1, x2, eps, &r);
			}
			else {
				ok = newton(fpr, eq, y, x1, x2, eps, &r);
				if (!ok) newtonFailed = 1;
			}

			if (ok && r >= a && r <= b && (!found || fabs(r - last) > eps)) {
				printf("x = %.*f\n", digits, r);
				last = r;
				found++;
			}
		}
		x1 = x2;
		f1 = f2;
		have = 1;
	}

	if (!found) {
		if (method == 2 && newtonFailed) {
			printf("Newton's method failed to converge on this interval (try bisection method or a narrower interval).\n");
		}
		else {
			printf("No roots found on the interval\n");
		}
	}
	else if (method == 2 && newtonFailed) {
		printf("Warning: Some root candidates were skipped because Newton's method failed to converge on them.\n");
	}
}
// Come to the dark side
// We have cookies
int main() {
	char ex;
	do {
		roots();
		printf("\nPress ESC to close program, or enter key to repeat...\n");
		ex = (char)_getch();
		printf("\n");
	} while (ex != 27);
	return 0;
}