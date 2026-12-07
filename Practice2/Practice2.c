#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <conio.h>
#include <math.h>

void triangleCalc(float, float, float);


int main()
{
	float a, b, c;
	int validInput;
	char exit;
	do {
		a = 0;
		b = 0;
		c = 0;
		validInput = 0;
		char next;
		do
		{
			printf("Enter positive value a: ");
			if (scanf("%f", &a) != 1) validInput = 0;
			else
			{
				next = getchar();
				if (next != '\n' && next != ' ')
					validInput = -1;
				else
				{
					printf("Enter positive value b: ");
					if (scanf("%f", &b) != 1) validInput = 0;
					else
					{
						next = getchar();
						if (next != '\n' && next != ' ')
							validInput = -1;
						else
						{
							printf("Enter positive value c: ");
							if (scanf("%f", &c) != 1) validInput = 0;
							else
							{
								next = getchar();
								if (next != '\n' && next != ' ')
									validInput = -1;
								else
									validInput = 1;
							}
						}
					}
				}
			}

			if (validInput == 0)
			{
				printf("Invalid input! Please enter numbers only.\n");
				while (getchar() != '\n');
				continue;
			}
			else if (validInput == -1)
			{
				printf("Invalid input! Please enter numbers only with .(not ,)\n");
				while (getchar() != '\n');
				continue;
			}

			if (a <= 0 || b <= 0 || c <= 0)
			{
				printf("Sides must be positive numbers!\n");
				validInput = 0;
			}
			else if (a + b <= c || a + c <= b || b + c <= a)
			{
				printf("The sum of any two sides must be greater than the third side!\n");
				validInput = 0;
			}
			else
				validInput = 1;

		} while (validInput != 1);


		triangleCalc(a, b, c);
		_getch();
		printf("\nClose program? (y/n): ");
		scanf(" %c", &exit);
	} while (exit != 'y' && exit != 'Y');	
	return 0;
}

void triangleCalc(float a, float b, float c)
{
	float p = (a + b + c) / 2;
	printf("Area: %f", sqrt(p * (p - a) * (p - b) * (p - c)));
	printf("\nPerimeter: %f", a + b + c);

	printf("\nHeight(a): %f", (2 * sqrt(p * (p - a) * (p - b) * (p - c))) / a);
	printf("\nHeight(b): %f", (2 * sqrt(p * (p - a) * (p - b) * (p - c))) / b);
	printf("\nHeight(c): %f", (2 * sqrt(p * (p - a) * (p - b) * (p - c))) / c);

	printf("\nBisector(a): %f", (2 * sqrt(b * c * p * (p - a))) / (b + c));
	printf("\nBisector(b): %f", (2 * sqrt(a * c * p * (p - b))) / (a + c));
	printf("\nBisector(c): %f", (2 * sqrt(a * b * p * (p - c))) / (a + b));

	printf("\nMedian(a): %f", 0.5 * sqrt(2 * (b * b) + 2 * (c * c) - (a * a)));
	printf("\nMedian(b): %f", 0.5 * sqrt(2 * (a * a) + 2 * (c * c) - (b * b)));
	printf("\nMedian(c): %f", 0.5 * sqrt(2 * (a * a) + 2 * (b * b) - (c * c)));
	printf("\n");
}