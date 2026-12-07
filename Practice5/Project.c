#include <stdio.h>
#include <conio.h>
#include <string.h>

#define N_STR 100
#define STR_SIZE 101

void clearInputBuffer() {
	char c;
	while ((c = getchar()) != '\n');
}

void sort(char** mass, int num) {
	int i, j;
	char* tmp;
	for (i = 0; i < num - 1; i++)
		for (j = i + 1; j < num; j++)
			if (strcmp(mass[i], mass[j]) > 0) {
				tmp = mass[i];
				mass[i] = mass[j];
				mass[j] = tmp;
			}
}

void sortStrings() {
	char list[N_STR][STR_SIZE]; 
	char* addr[N_STR];            
	char err, c;
	int i, k, n, len;

	do {
		err = 0;
		printf("Number of strings (1-%d): ", N_STR);
		if (scanf_s("%d", &n) != 1) {
			err = 1;
			printf("Invalid input, enter only numbers\n");
			clearInputBuffer();
			continue;
		}
		while ((c = getchar()) == ' ' || c == '\t');
		if (c != '\n') {
			err = 1;
			printf("Invalid input, enter only numbers\n");
			clearInputBuffer();
			continue;
		}
		else if (n < 1 || n > N_STR) {
			err = 1;
			printf("Number must be between 1 and %d\n", N_STR);
		}
	} while (err != 0);

	do {
		err = 0;
		printf("Number of characters in a string (1-%d): ", STR_SIZE - 1);
		if (scanf_s("%d", &len) != 1) {
			err = 1;
			printf("Invalid input, enter only numbers\n");
			clearInputBuffer();
			continue;
		}
		while ((c = getchar()) == ' ' || c == '\t');
		if (c != '\n') {
			err = 1;
			printf("Invalid input, enter only numbers\n");
			clearInputBuffer();
			continue;
		}
		else if (len < 1 || len > STR_SIZE - 1) {
			err = 1;
			printf("Number must be between 1 and %d\n", STR_SIZE - 1);
		}
	} while (err != 0);

	for (i = 0; i < n; i++) {
		do {
			err = 0;
			printf("%d >> ", i + 1);
			if (scanf_s("%s", list[i], STR_SIZE) != 1) { 
				err = 1;
				printf("String is too long!\n"); 
				clearInputBuffer();
				continue;
			}
			while ((c = getchar()) == ' ' || c == '\t');
			if (c != '\n') {                             
				err = 1;
				printf("Enter one word without spaces\n");
				clearInputBuffer();
				continue;
			}
			k = (int)strlen(list[i]);
			if (k > len) {
				err = 1;
				printf("String must contain 1-%d characters\n", len);
			}
		} while (err != 0);
	}

	printf("\nBefore sorting:\n");
	for (i = 0; i < n; i++) printf("%d >> %s\n", i + 1, list[i]);

	for (i = 0; i < n; i++) addr[i] = list[i];
	sort(addr, n);

	printf("\nAfter sorting:\n");
	for (i = 0; i < n; i++) printf("%d >> %s\n", i + 1, addr[i]);
}

int main() {
	char ex;
	do {
		sortStrings();
		printf("\nPress ESC to close program\n");
		ex = _getch();
	} while (ex != 27);
	return 0;
}