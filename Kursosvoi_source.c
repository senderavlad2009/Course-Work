#define _CRT_SECURE_NO_WARNINGS
/*====================================================================================================
Программа анализа функций Y(x) и V(x), работы с табуляцией, графиками этих функций, а также массивами.
Автор: студент Шендера В.Д. (вариант 34)
====================================================================================================
*/

#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#define _USE_MATH_DEFINES
//размер окна консоли 120 * 30
#define width 120
#define height 30

//число e
#define E 2.71828182846
#define M_PI 3.14159265358979323846

/*
* вычисляет значение функции F1(x)
* x - аргумент функции F1(x)
* возвращает значение функции F1 при заданном x
*/
double F1(double x);

/*
* вычисляет значение функции F2(x)
* x - аргумент функции F2(x)
* возвращает значение функции F2 при заданном x
*/
double F2(double x);

/*
* вычисляет значение суммы ряда
* x - аргумент арифметического выражения, задающего ряд
* возвращает сумму ряда
* используется в функции F2(x)
*/
double sum(double x);

//тип указателя
typedef double (*pF) (double);

/*
* вычисляет значения функции на интервале от xn до xk
* f - табулируемая функция, xn - левая граница интервала, xk - правая граница, type - тип интервала, h - шаг
* возвращает табуляцию функции, где первый столбец - значения аргументов, 2 - значения функции
*/
void tab_F(pF f, double xn, double xk, int type_int, double h);

/*
* выводит график функции звездочками в консоль га промежутке от xn до xk
* f - табулируемая функция, xn - начальное значение промежутка, xk - конечное значение промежутка
* возвращает график функции, состоящий из звездочек в консоль
*/
void plot(pF f, double xn, double xk);



/*
* считает 10 значений функции от начального x с шагом h (ПЗ 2 пункт 1б)
* f - передаваемая функция, xmin - начальное значение, h - шаг, results - указывает на начало массива 
* возвращает 1 
*/
double xmin_h(pF f, double xmin, double h, double *results);

/*
* 
* 
* 
*/
double random(pF, double, double, int);

int main()
{
	setlocale(LC_ALL, "RUS");
	//что бы каждая генерация случайных чисел отличалась друг от друга
	srand(time(NULL));

	// выбор для первого switch (выбирается с чем поработать), выбор для второго switch (выбирается что конкретно сделать)
	// и выбор функции
	int choice_first, choice_second, choice_func;

	//массив заданного набора значениц аргумента x (ПЗ 2 пункт 1а)

	// массив в кторый будут записаны 10 значений функции от начального x с шагом h (ПЗ 2 пункт 1б)
	double results[10];

	//аргумент для функций F1 и F2, начальное и конечное значение интервала, шаг для табулирования функций
	double x, xn, xk, h;

	// тип интервала для табулирования функций
	int type_int;

	printf("Здравствуйте! Это программа анализа функций. Она позволяет вычислять значения,");
	printf(" табулировать функции, строить их графики и работать с массивами\n");
	do {
		printf("С чем поработать?\n");
		printf("1. Со значениями функций\n");
		printf("2. С табулированием функций\n");
		printf("3. С графиками функций\n");
		printf("4. С массивом\n");
		printf("0. Ни с чем, завершить работу программы\n");
		scanf("%d", &choice_first);

		int choice_curr = choice_first;
		if (choice_curr != 0) {
			do {
				switch (choice_first) {
				case 1: {
					printf("Что сделать?:\n");
					printf("1. Вычислить значение функции \n");
					//printf("2. Вычислить значение функции F2(x) (ПЗ 1)\n");
					printf("2. Вычислить 10 первых значений функции от заданного x с шагом h \n");
					scanf("%d", &choice_second);

					printf("Какую функцию использовать?\n");
					printf("1. F1(x)\n");
					printf("2. F2(x)\n");
					scanf("%d", &choice_func);
					switch (choice_second) {
					case 1:
						printf("Введите x:\n");
						scanf("%lf", &x);
						choice_func == 1 ? printf("%lf\n", F1(x)) : printf("%lf\n", F2(x));
						break;
					case 2:
						printf("Введите начальное значение x и шаг:\n");
						scanf("%lf%lf", &xn, &h);
						choice_func == 1 ? xmin_h(F1, xn, h, results) : xmin_h(F2, xn, h, results);
						for (int i = 0; i < 10; i++, xn += h) {
							printf("f(%lf) = %lf\n", xn, results[i]);
						}
						break;
					}
					break;
				}
				case 2: {
					printf("Выберите действие:\n");
					printf("1. Табулировать функцию F1(x) (ПЗ 1)\n");
					printf("2. Табулировать функцию F2(x) (ПЗ 1)\n");
					scanf("%d", &choice_second);

					printf("Выберите тип интервала:\n");
					printf("1. Интервал (xn, xk)\n");
					printf("2. Полуинтервал [xn, xk)\n");
					printf("3. Полуинтервал (xn, xk]\n");
					printf("4. Отрезок [xn, xk]\n");
					scanf("%d", &type_int);

					printf("Введите начальное, конечное значения x и шаг:\n");
					scanf("%lf %lf %lf", &xn, &xk, &h);
					switch (choice_second) {
					case 1:
						tab_F(F1, xn, xk, type_int, h);
						break;
					case 2:
						tab_F(F2, xn, xk, type_int, h);
						break;
					}
					break;
				}
				case 3: {
					printf("Выберите действие:\n");
					printf("1. Построить график функции 1 (ПЗ 1)\n");
					printf("2. Построить график функции 2 (ПЗ 1)\n");
					scanf("%d", &choice_func);
					printf("Введите начало и конец промежутка, на котором будет отображена функция:\n");
					scanf("%lf %lf", &xn, &xk);
					switch (choice_func) {
					case 1: 
						plot(F1, xn, xk);
						break;
					case 2:
						plot(F2, xn, xk);
						break;
					}
					break;
				}
				case 4: {
					printf("?????????????????\n");
					break;
				}
				}
				printf("Хотите поработать с чем-то другим? (1 - да, 0 - нет)\n");
				scanf("%d", &choice_curr);
			} while (choice_curr == 0);
		}
	} while (choice_first != 0);
	return 0;
}

double F1(double x)
{
	return (atan(x) + pow(cos(2 * x), 2)) / (1 + fabs(x));
}

double sum(double x)
{
	int k = 1;
	double res = 0;
	for (k; k <= 5; k++)
	{
		res = res + (pow(x, k) / k);
	}
	return res;
}

double F2(double x)
{
	if (x > 0)
	{
		return sum(x);
	}
	else return pow(E, x) + pow(1 - x, 0.5);
}

void tab_F(pF f, double xn, double xk, int type_int, double h) {
	double k = xn;
	printf("----x----------F(x)-----\n");
	if (type_int == 1) {
		for (xn; xn < xk; xn = xn + h) {
			if (k != xn) printf("%lf | %lf\n", xn, f(xn));
		}
	}

	else if (type_int == 2) {
		for (xn; xn < xk; xn = xn + h) printf("%lf | %lf\n", xn, f(xn));
	}

	else if (type_int == 3) {
		for (xn; xn <= xk; xn = xn + h) {
			if (k != xn) printf("%lf | %lf\n", xn, f(xn));
		}
	}
	
	else {
		for (xn; xn <= xk; xn = xn + h) printf("%lf | %lf\n", xn, f(xn));
	}
	printf("-----------------------\n\n");
}

void plot(pF f, double x0, double x1)
{
	char screen[width][height];
	//массив значений y для каждого x
	double x, y[width];
	double y0 = 0, y1 = 0;
	double hx, hy;
	int i, j;
	int Ox, Oy;
	// на widtn точек существует width - 1 помежутков
	hx = (x1 - x0) / (width - 1); //шаг по оси x
	//нахождение значений y для каждой точки x. Определение масштаба по оси y  
	for (i = 0, x = x0;i < width; ++i, x += hx) {
		y[i] = f(x);
		if (y[i] < y0) y0 = y[i];
		if (y[i] > y1) y1 = y[i];
	}
	hy = (y1 - y0) / (height - 1); //шаг по оси y
	Oy = (int)(y1 / hy + 0.5);
	Ox = (int)((0. - x0) / hx + 0.5);

	//заполнение масиив screen пробелами для корректного вывода графика
	for (i = 0; i <= width - 1; i++)
	{
		for (j = 0; j <= height - 1; j++)
		{
			screen[i][j] = ' ';
		}
		printf("\n");
	}

	//положение осей
	for (j = 0; j < height; j++)
	{
		for (i = 0; i < width; i++)
		{
			if (i == Ox) screen[i][j] = '|';
			else if (j == Oy) screen[i][j] = '-';
			else if (i == Ox && j == Oy) screen[i][j] = '+';
		}
	}

	//положение графика
	for (i = 0;i < width; ++i) {
		j = (int)((y1 - y[i]) / hy + 0.5);
		screen[i][j] = '*';
	}

	//отрисовка графика и осей
	for (j = 0;j < height; ++j) {
		for (i = 0;i < width; ++i)  putchar(screen[i][j]);
		putchar('\n');
	}

}

double xmin_h(pF f, double xmin, double h, double *results) {
	for (int i = 0; i < 10; i++, xmin += h) {
		results[i] = f(xmin);
	}
	return 1;
}

double random(pF f, double xmin, double xmax, int N) {
	for (int i = 0; i < N; i++) {
		//генерация случайных чисел
		int res = (int)xmin + ((int)rand() % (int)(xmax - xmin + 1));
		printf("%lf\n", f(res));
	}
}

