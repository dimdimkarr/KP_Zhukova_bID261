#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <float.h>
#include <stdlib.h>
#include <time.h>

/* Ширина текстового графика */
#define GRAPH_WIDTH 60
/* Максимум точек в одной таблице для удобного вывода в консоль */
#define MAX_POINTS 500
/* Верхний предел суммы в функции V(x) */
#define SUM_LIMIT 9
/* Количество значений в режиме последовательного расчета */
#define SEQUENCE_COUNT 10
/* DBL_EPSILON — разница между 1.0 и ближайшим большим представимым double.
   Коэффициент 8 задает небольшой запас в восемь машинных эпсилон,
   компенсирующий накопленную погрешность вычисления узлов сетки
   и их сравнения с границами. */
#define GRID_TOL (8.0 * DBL_EPSILON)

typedef double (*Function)(double);

double func_y(double x);
double func_v(double x);
int is_defined(Function func, double x);
double calculate_value(Function func, double x);
void print_interval_table(Function func, double xmin, double xmax,
    double dx, int points_count, int type);
int count_points(double xmin, double xmax, double dx);
int in_interval(double x, double xmin, double xmax, int type);
double grid_value(double start, int index, double step);
double interval_grid_value(double xmin, double xmax, int index, double dx);

int main(void)
{
    int choice, type, points_count;
    int i, j, input_result, found, point_col, axis_col;
    int function_choice, value_count, random_count;
    double x, y, xmin, xmax, dx, x0;
    double ymin, ymax, range;
    /* DBL_MAX используется как маркер точки, для которой значение графика не вычислено. */
    double graph_values[MAX_POINTS + 2];
    Function selected_func;

    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned int)time(NULL));

    printf("************************************************************\n");
    printf("*                    КУРСОВОЙ ПРОЕКТ                        *\n");
    printf("* Назначение: анализ и табулирование функций               *\n");
    printf("* Y(x) = sin(x+1) * exp(-(x*x-2))                           *\n");
    printf("* V(x) = ln|cbrt(x)|, если x > 0                            *\n");
    printf("*        сумма k^(x*x), k = 1..9, если x < 0               *\n");
    printf("* V(0) не определена                                       *\n");
    printf("* Дробные числа вводятся через точку                        *\n");
    printf("* Автор: Жукова Дарья Николаевна, группа БИД-261           *\n");
    printf("************************************************************\n");

    while (1)
    {
        printf("\n=============== ГЛАВНОЕ МЕНЮ ===============\n");
        printf("Y(x) = sin(x+1) * exp(-(x*x-2))\n");
        printf("V(x) = ln|cbrt(x)| при x > 0; сумма k^(x*x), k=1..9, при x < 0\n");
        printf("Вычисление в точке:\n");
        printf("1 - Вычислить Y(x)\n");
        printf("2 - Вычислить V(x)\n");
        printf("Таблицы и графики на промежутке:\n");
        printf("3 - Таблица Y(x)\n");
        printf("4 - Таблица V(x)\n");
        printf("5 - График Y(x)\n");
        printf("6 - График V(x)\n");
        printf("Дополнительные режимы расчета:\n");
        printf("7 - Для заданного набора значений x\n");
        printf("8 - Для 10 значений от x0 с шагом dx\n");
        printf("9 - Для N случайных значений на интервале\n");
        printf("0 - Завершение работы\n");
        printf("Ваш выбор: ");
        input_result = scanf("%d", &choice);
        if (input_result != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 1;
        }

        if (choice == 0) break;
        if (choice < 1 || choice > 9)
        {
            printf("Нет такого пункта меню.\n");
            continue;
        }

        if (choice == 1 || choice == 2)
        {
            selected_func = (choice == 1) ? func_y : func_v;
            printf("Введите x: ");
            input_result = scanf("%lf", &x);
            if (input_result != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 1;
        }
    
            /* isfinite отсекает NaN и бесконечности до дальнейших вычислений. */
            if (!isfinite(x))
            {
                printf("Аргумент должен быть конечным числом.\n");
                continue;
            }
            if (!is_defined(selected_func, x))
            {
                printf("Функция не определена в данной точке.\n");
                continue;
            }
            y = calculate_value(selected_func, x);
            if (isfinite(y)) printf("Результат: %.6f\n", y);
            else printf("Результат выходит за пределы типа double.\n");
            continue;
        }

        if (choice >= 3 && choice <= 6)
        {
            selected_func = (choice == 3 || choice == 5) ? func_y : func_v;
            printf("\nТип промежутка:\n");
            printf("1 - [xmin; xmax]\n");
            printf("2 - (xmin; xmax)\n");
            printf("3 - [xmin; xmax)\n");
            printf("4 - (xmin; xmax]\n");
            printf("Ваш выбор: ");
            input_result = scanf("%d", &type);
            if (input_result != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 1;
        }
                if (type < 1 || type > 4)
            {
                printf("Нет такого типа промежутка.\n");
                continue;
            }

            printf("Введите xmin и xmax: ");
            input_result = scanf("%lf %lf", &xmin, &xmax);
            if (input_result != 2)
            {
                printf("Ошибка ввода. Программа завершена.\n");
                return 1;
            }
    
            printf("Введите шаг dx: ");
            input_result = scanf("%lf", &dx);
            if (input_result != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 1;
        }
    
            if (!isfinite(xmin) || !isfinite(xmax) || xmin >= xmax ||
                !isfinite(dx) || dx <= 0.0)
            {
                printf("Некорректные границы или шаг.\n");
                continue;
            }
            points_count = count_points(xmin, xmax, dx);
            if (points_count <= 0 || points_count > MAX_POINTS + 2)
            {
                printf("Количество точек превышает допустимое значение %d.\n", MAX_POINTS);
                continue;
            }
            found = 0;
            for (i = 0; i < points_count; i++)
            {
                x = interval_grid_value(xmin, xmax, i, dx);
                if (in_interval(x, xmin, xmax, type)) found++;
            }
            if (found > MAX_POINTS || found == 0)
            {
                printf("В промежутке должно быть от 1 до %d точек.\n", MAX_POINTS);
                continue;
            }

            if (choice == 3 || choice == 4)
            {
                print_interval_table(selected_func, xmin, xmax, dx,
                    points_count, type);
                continue;
            }

            found = 0;
            /* Начальные значения для поиска минимума и максимума функции. */
            ymin = DBL_MAX;
            ymax = -DBL_MAX;
            /* Определение минимального и максимального значений функции */
            for (i = 0; i < points_count; i++)
            {
                x = interval_grid_value(xmin, xmax, i, dx);
                /* DBL_MAX отмечает узел, для которого значение функции недоступно. */
                graph_values[i] = DBL_MAX;
                if (!in_interval(x, xmin, xmax, type) ||
                    !is_defined(selected_func, x)) continue;
                y = calculate_value(selected_func, x);
                if (!isfinite(y)) continue;
                graph_values[i] = y;
                if (y < ymin) ymin = y;
                if (y > ymax) ymax = y;
                found = 1;
            }
            if (!found)
            {
                printf("Нет значений для построения графика.\n");
                continue;
            }
            range = ymax - ymin;
            if (!isfinite(range))
            {
                printf("Слишком большой диапазон значений.\n");
                continue;
            }
            axis_col = -1;
            if (ymin <= 0.0 && ymax >= 0.0)
            {
                if (range == 0.0) axis_col = GRAPH_WIDTH / 2;
                else axis_col = (int)((0.0 - ymin) / range * (GRAPH_WIDTH - 1));
            }

            printf("\nГрафик функции %s\n",
                selected_func == func_y ? "Y(x)" : "V(x)");
            printf("Значения: от %.8g до %.8g\n\n", ymin, ymax);
            for (i = 0; i < points_count; i++)
            {
                x = interval_grid_value(xmin, xmax, i, dx);
                if (!in_interval(x, xmin, xmax, type)) continue;
                printf("%14.8g : ", x);
                if (!is_defined(selected_func, x))
                {
                    printf("функция не определена\n");
                    continue;
                }
                if (graph_values[i] == DBL_MAX)
                {
                    printf("переполнение\n");
                    continue;
                }
                y = graph_values[i];
                if (range == 0.0) point_col = GRAPH_WIDTH / 2;
                else point_col = (int)((y - ymin) / range * (GRAPH_WIDTH - 1));
                if (point_col < 0) point_col = 0;
                if (point_col >= GRAPH_WIDTH) point_col = GRAPH_WIDTH - 1;
                for (j = 0; j < GRAPH_WIDTH; j++)
                {
                    if (j == point_col) putchar('*');
                    else if (j == axis_col) putchar('|');
                    else putchar(' ');
                }
                printf("\n");
            }
            continue;
        }

        printf("Выберите функцию: 1 - Y(x), 2 - V(x): ");
        input_result = scanf("%d", &function_choice);
        if (input_result != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 1;
        }
        if (function_choice != 1 && function_choice != 2)
        {
            printf("Нет такой функции.\n");
            continue;
        }
        selected_func = (function_choice == 1) ? func_y : func_v;

        if (choice == 7)
        {
            printf("Введите количество значений x: ");
            input_result = scanf("%d", &value_count);
            if (input_result != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 1;
        }
                if (value_count <= 0 || value_count > MAX_POINTS)
            {
                printf("Количество должно быть от 1 до %d.\n", MAX_POINTS);
                continue;
            }
            printf("\nТаблица значений функции %s\n",
                selected_func == func_y ? "Y(x)" : "V(x)");
            printf("+------------+-----------------+\n");
            printf("|     x      |    Значение     |\n");
            printf("+------------+-----------------+\n");
            for (i = 0; i < value_count; i++)
            {
                printf("Введите x[%d]: ", i + 1);
                input_result = scanf("%lf", &x);
                if (input_result != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 1;
        }
                        if (!isfinite(x))
                {
                    printf("Аргумент должен быть конечным числом.\n");
                    i--;
                    continue;
                }
                if (!is_defined(selected_func, x))
                    printf("| %14.8g | %15s |\n", x, "не определена");
                else
                {
                    y = calculate_value(selected_func, x);
                    if (isfinite(y)) printf("| %14.8g | %15.6f |\n", x, y);
                    else printf("| %14.8g | %15s |\n", x, "переполнение");
                }
            }
            printf("+------------+-----------------+\n");
        }
        else if (choice == 8)
        {
            printf("Введите x0 и шаг dx: ");
            input_result = scanf("%lf %lf", &x0, &dx);
            if (input_result != 2)
            {
                printf("Ошибка ввода. Программа завершена.\n");
                return 1;
            }
                if (!isfinite(x0) || !isfinite(dx) || dx <= 0.0)
            {
                printf("x0 должен быть конечным, шаг dx — положительным.\n");
                continue;
            }
            printf("Расчет для x0 = %.8g, шаг dx = %.8g\n", x0, dx);
            printf("\nТаблица значений функции %s\n",
                selected_func == func_y ? "Y(x)" : "V(x)");
            printf("+------------+-----------------+\n");
            printf("|     x      |    Значение     |\n");
            printf("+------------+-----------------+\n");
            for (i = 0; i < SEQUENCE_COUNT; i++)
            {
                x = grid_value(x0, i, dx);
                if (!isfinite(x))
                {
                    printf("| %10s | %15s |\n", "ошибка", "переполнение");
                    continue;
                }
                if (!is_defined(selected_func, x))
                    printf("| %14.8g | %15s |\n", x, "не определена");
                else
                {
                    y = calculate_value(selected_func, x);
                    if (isfinite(y)) printf("| %14.8g | %15.6f |\n", x, y);
                    else printf("| %14.8g | %15s |\n", x, "переполнение");
                }
            }
            printf("+------------+-----------------+\n");
        }
        else
        {
            printf("Введите xmin и xmax: ");
            input_result = scanf("%lf %lf", &xmin, &xmax);
            if (input_result != 2)
            {
                printf("Ошибка ввода. Программа завершена.\n");
                return 1;
            }
                if (!isfinite(xmin) || !isfinite(xmax) || xmin >= xmax)
            {
                printf("Некорректные границы интервала.\n");
                continue;
            }
            printf("Введите количество случайных значений N: ");
            input_result = scanf("%d", &random_count);
            if (input_result != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 1;
        }
                if (random_count <= 0 || random_count > MAX_POINTS)
            {
                printf("Количество должно быть от 1 до %d.\n", MAX_POINTS);
                continue;
            }
            printf("\nТаблица значений функции %s\n",
                selected_func == func_y ? "Y(x)" : "V(x)");
            printf("+------------+-----------------+\n");
            printf("|     x      |    Значение     |\n");
            printf("+------------+-----------------+\n");
            for (i = 0; i < random_count; i++)
            {
                x = xmin + ((double)rand() + 1.0) /
                    ((double)RAND_MAX + 2.0) * (xmax - xmin);
                if (!is_defined(selected_func, x))
                    printf("| %14.8g | %15s |\n", x, "не определена");
                else
                {
                    y = calculate_value(selected_func, x);
                    if (isfinite(y)) printf("| %14.8g | %15.6f |\n", x, y);
                    else printf("| %14.8g | %15s |\n", x, "переполнение");
                }
            }
            printf("+------------+-----------------+\n");
        }
    }

    printf("\nПрограмма завершена.\n");
    return 0;
}

/* Вычисляет значение функции Y(x) */
double func_y(double x)
{
    return sin(x + 1.0) * exp(-(x * x - 2.0));
}

/* Вычисляет значение кусочной функции V(x) */
double func_v(double x)
{
    double result = 0.0;
    int k;

    if (x > 0.0)
        result = log(fabs(cbrt(x)));
    else if (x < 0.0)
    {
        for (k = 1; k <= SUM_LIMIT; k++)
            result += pow((double)k, x * x);
    }
    else
        return 0.0; /* В точке x = 0 вызов блокируется функцией is_defined. */

    return result;
}

/* Табулирует функцию, переданную по указателю, по образцу ЛР22. */
void print_interval_table(Function func, double xmin, double xmax,
    double dx, int points_count, int type)
{
    int i;
    double x, y;

    printf("\nТаблица значений функции %s\n",
        func == func_y ? "Y(x)" : "V(x)");
    printf("+------------+-----------------+\n");
    printf("|     x      |    Значение     |\n");
    printf("+------------+-----------------+\n");

    for (i = 0; i < points_count; i++)
    {
        x = interval_grid_value(xmin, xmax, i, dx);
        if (!in_interval(x, xmin, xmax, type)) continue;

        if (!is_defined(func, x))
            printf("| %14.8g | %15s |\n", x, "не определена");
        else
        {
            y = func(x);
            if (isfinite(y)) printf("| %14.8g | %15.6f |\n", x, y);
            else printf("| %14.8g | %15s |\n", x, "переполнение");
        }
    }

    printf("+------------+-----------------+\n");
}

/* Вычисляет значение функции, переданной по указателю, как в ЛР22. */
double calculate_value(Function func, double x)
{
    return func(x);
}

/* Проверяет, определена ли выбранная функция в точке x */
int is_defined(Function func, double x)
{
    /* Проверка исключает NaN и бесконечные значения аргумента. */
    if (!isfinite(x)) return 0;
    if (func == func_y) return 1;
    return x != 0.0;
}

/* Определяет количество узлов равномерной сетки */
int count_points(double xmin, double xmax, double dx)
{
    double steps;

    if (!isfinite(xmin) || !isfinite(xmax) || !isfinite(dx) || dx <= 0.0)
        return -1;

    steps = (xmax - xmin) / dx;
    if (!isfinite(steps) || steps > MAX_POINTS + 1.0)
        return -1;

    /* Учитывается только погрешность округления числа шагов. */
    return (int)floor(steps + GRID_TOL * fmax(1.0, fabs(steps))) + 1;
}

/* Вычисляет узел сетки и исправляет погрешность около нуля. */
double grid_value(double start, int index, double step)
{
    double offset = index * step;
    double x = start + offset;
    double tolerance = GRID_TOL * (fabs(start) + fabs(offset));

    if (fabs(x) <= tolerance) x = 0.0;
    return x;
}

/* Вычисляет узел сетки с точным учетом правой границы. */
double interval_grid_value(double xmin, double xmax, int index, double dx)
{
    double x = grid_value(xmin, index, dx);
    double tolerance = GRID_TOL * (fabs(xmin) + fabs(index * dx) + fabs(xmax));

    if (fabs(x - xmax) <= tolerance) x = xmax;
    return x;
}

/* Проверяет принадлежность точки промежутку без расширения его границ */
int in_interval(double x, double xmin, double xmax, int type)
{
    if (x < xmin || x > xmax) return 0;
    if ((type == 2 || type == 4) && x == xmin) return 0;
    if ((type == 2 || type == 3) && x == xmax) return 0;
    return 1;
}
