#include <stdio.h>
#include <conio.h>

void clearInputBuffer() {
	char c;
	while ((c = getchar()) != '\n');
}

int dayCount(int year, int month) {
	int daysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	if ((year % 100 != 0 && year % 4 == 0) || (year % 100 == 0 && year % 400 == 0)) { daysInMonth[1] = 29; }

	return daysInMonth[month - 1];
}

void dayOfWeek(int, int, int);

int main()
{
	char key, err, c;
	int year, month, day;
	do {
		do {
			err = 0;
			printf("Enter a day: ");
			if (scanf_s("%d", &day) != 1) {
				err = 1;
				printf("Invalid input, enter only numbers\n");
				clearInputBuffer();
				continue;
			}
			while ((c = getchar()) == ' ' || c == '\t');
			if (c != '\n') {
				printf("Invalid input, enter only numbers\n");
				clearInputBuffer();
				err = 1;
				continue;
			}
			do {
				err = 0;
				printf("Enter a month as number: ");
				if (scanf_s("%d", &month) != 1) {
					err = 1;
					//fflush(stdin);
					clearInputBuffer();
					printf("Invalid input, enter a number\n");
					continue;
				}
				while ((c = getchar()) == ' ' || c == '\t');
				if (c != '\n') {
					printf("Invalid input, enter a number\n");
					clearInputBuffer();
					err = 1;
					continue;
				}
				else if (month < 1 || month>12) {
					err = 1;
					printf("Month must be between 1 & 12\n");
				}
			} while (err != 0);
			do {
				err = 0;
				printf("Enter year between 1900 and 2099: ");
				if (scanf_s("%d", &year) != 1) {
					printf("Invalid input, enter a number\n");
					//fflush(stdin);
					clearInputBuffer();
					err = 1;
					continue;
				}
				while ((c = getchar()) == ' ' || c == '\t');
				if (c != '\n') {
					printf("Invalid input, enter a number\n");
					clearInputBuffer();
					err = 1;
					continue;
				}
				else if (year < 1900 || year > 2099) {
					err = 1;
					printf("Year must be between 1900 & 2099\n");
				}
			} while (err != 0);
			if (day > dayCount(year, month) || day < 1) {
				err = 1;
				printf("Enter correct days in month\n");
			}

		} while (err != 0);
		
		dayOfWeek(year, month, day);

		printf("Press Enter to close(ESC to continue)\n");
		key = _getch();
	} while (key != 13);
	return 0;
}

void dayOfWeek(int year, int month, int day) {
	int n;
	if (month > 2) { n = 0; }
	else if ((year % 100 != 0 && year % 4 == 0) || (year % 100 == 0 && year % 400 == 0)) { n = 1; }
	else { n = 2; }
	int date = ((int)(365.25 * year) + (int)(30.56 * month) + day + n) % 7;
	switch (date)
	{
	case 0:
		printf("Monday\n");break;
	case 1:
		printf("Tuesday\n"); break;
	case 2:
		printf("Wednesday\n"); break;
	case 3:
		printf("Thursday\n"); break;
	case 4:
		printf("Friday\n"); break;
	case 5:
		printf("Saturday\n"); break;
	case 6:
		printf("Sunday\n"); break;
	default:
		break;
	}
}