#define _CRT_SECURE_NO_WARNINGS		// потрібно для visual studio оскільки фунція scanf є застарілою 
#include <stdio.h>
#include <conio.h>

int roman(int, int, int, char, char);

int main()
{
	int a;
	printf("ENTER YOUR NUMBER: ");
	scanf("%d", &a);
	a = roman(a, 1000, 0, 'M', '-');
	a = roman(a, 500, 100, 'D', 'M');
	a = roman(a, 100, 100, 'C', 'D');
	a = roman(a, 50, 10, 'L', 'C');
	a = roman(a, 10, 10, 'X', 'L');
	a = roman(a, 5, 1, 'V', 'X');
	a = roman(a, 1, 1, 'I', 'V');
	_getch();
}

int roman(int i, int j, int nb, int c, char cb)
{
	if (j == 1000)
	{
		while (i >= j) {
			putchar(c); i = i - j;
		}
	}
	else
	{
		while (i >= j)
		{
			if (i / nb == 9 || i / nb == 4) 
			{ 
				if (nb == 100) { putchar('C'); }
				else if (nb == 10) { putchar('X'); }
				else { putchar('I'); }
				putchar(cb); 
				if (i / nb == 9) { i = i - (nb * 9); }
				else { i = i - (nb * 4); }
			}
			else
			{
				putchar(c);
				i = i - j;
			}
		}
	}
	return i;
}