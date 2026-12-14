/*
 * Файл: main.c
 * Автор: Бережной П.А., группа бИД-261
 * Содержит главную функцию и реализацию курсового проекта
 * по табулированию функций Y(x) и V(x).
 */

 /* Подключение стандартных библиотек */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

/* Определение констант */
#define MAX_POINTS 200      /* Максимальное количество точек */
#define GRAPH_WIDTH 60      /* Ширина графика в символах */
#define EPS 1e-9            /* Допуск для сравнения вещественных чисел */
#define COEF_23 2.3         /* Коэффициент 2.3 в функции V(x) */
#define LIM_X_V 2.5         /* Граница для кусочной функции V(x) */
#define LEN_POINTS_10 10    /* Количество точек в п.8 задания */

/* ================= ПРОТОТИПЫ ФУНКЦИЙ ================= */
void print_greeting(void);
double calc_func_y(double x);
double calc_func_v(double x);
int check_validity(double x);
int generate_points(double start, double end, double step, int type, double* points);
void print_table(int func_num, double* points, int count);
void draw_graph(int func_num, double* points, int count);

/* ================= ГЛАВНАЯ ФУНКЦИЯ ================= */
int main(void) {
    int menu_choice, interval_type, func_num, count, i;
    double arg_x, res_y, step, start, end;
    double points_arr[MAX_POINTS];
    double values_arr[MAX_POINTS];

    /* Настройка кодировки и генератора случайных чисел */
    setlocale(LC_CTYPE, ".UTF8");
    srand((unsigned)time(NULL));

    print_greeting();

    do {
        printf("\n=== ГЛАВНОЕ МЕНЮ ===\n");
        printf("1 - Вычислить Y(x) в точке\n");
        printf("2 - Вычислить V(x) в точке\n");
        printf("3 - Таблица Y(x) на промежутке\n");
        printf("4 - Таблица V(x) на промежутке\n");
        printf("5 - График Y(x) на промежутке\n");
        printf("6 - График V(x) на промежутке\n");
        printf("7 - Таблица для заданного набора x\n");
        printf("8 - Таблица для 10 точек от xmin с шагом dx\n");
        printf("9 - Таблица для N случайных значений\n");
        printf("0 - Завершение работы\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &menu_choice) != 1) return 1;

        switch (menu_choice) {
        case 1:
        case 2:
            printf("Введите значение x: ");
            if (scanf("%lf", &arg_x) != 1) return 1;
            if (!check_validity(arg_x)) {
                printf("Ошибка: аргумент не является числом\n");
            }
            else {
                res_y = (menu_choice == 1) ? calc_func_y(arg_x) : calc_func_v(arg_x);
                printf("%s = %.6g\n", (menu_choice == 1) ? "Y(x)" : "V(x)", res_y);
            }
            break;

        case 3:
        case 4:
        case 5:
        case 6:
            func_num = (menu_choice == 3 || menu_choice == 5) ? 1 : 2;
            printf("Тип промежутка (1-[a;b], 2-(a;b), 3-(a;b], 4-[a;b)): ");
            if (scanf("%d", &interval_type) != 1 || interval_type < 1 || interval_type > 4) {
                printf("Ошибка: тип промежутка от 1 до 4\n");
                break;
            }
            printf("Введите начало, конец и шаг (a b dx): ");
            if (scanf("%lf %lf %lf", &start, &end, &step) != 3) return 1;
            if (start > end || step <= 0) {
                printf("Ошибка: неверные параметры промежутка\n");
                break;
            }
            count = generate_points(start, end, step, interval_type, points_arr);
            if (count == 0) {
                printf("Промежуток пуст\n");
                break;
            }
            if (menu_choice == 3 || menu_choice == 4) {
                print_table(func_num, points_arr, count);
            }
            else {
                draw_graph(func_num, points_arr, count);
            }
            break;

        case 7:
        case 8:
        case 9:
            printf("Выберите функцию (1-Y(x), 2-V(x)): ");
            if (scanf("%d", &func_num) != 1 || func_num < 1 || func_num > 2) {
                printf("Ошибка выбора функции\n");
                break;
            }
            if (menu_choice == 7) {
                printf("Введите количество значений: ");
                if (scanf("%d", &count) != 1 || count < 1 || count > MAX_POINTS) break;
                printf("Введите значения x: ");
                for (i = 0; i < count; i++) {
                    if (scanf("%lf", &points_arr[i]) != 1) return 1;
                }
            }
            else if (menu_choice == 8) {
                printf("Введите xmin и шаг dx: ");
                if (scanf("%lf %lf", &start, &step) != 2 || step <= 0) break;
                count = LEN_POINTS_10;
                for (i = 0; i < count; i++) {
                    points_arr[i] = start + i * step;
                }
            }
            else {
                printf("Введите N, xmin, xmax: ");
                if (scanf("%d %lf %lf", &count, &start, &end) != 3 || count < 1 || count > MAX_POINTS || start >= end) break;
                for (i = 0; i < count; i++) {
                    points_arr[i] = start + (end - start) * rand() / (RAND_MAX + 1.0);
                }
            }
            print_table(func_num, points_arr, count);
            break;

        case 0:
            printf("Работа программы завершена.\n");
            break;

        default:
            printf("Неверный пункт меню.\n");
            break;
        }
    } while (menu_choice != 0);

    return 0;
}

/* ================= РЕАЛИЗАЦИЯ ФУНКЦИЙ ================= */

/*
 * Выводит приветствие и назначение программы.
 */
void print_greeting(void) {
    printf("**************************************************\n");
    printf("*              КУРСОВОЙ ПРОЕКТ                   *\n");
    printf("* Назначение: Анализ и табулирование функций     *\n");
    printf("* Y(x) = |sin^2(x) - 0.25*cos^3(x)|              *\n");
    printf("* V(x) = 4ln(2.3x-1) при x>2.5                   *\n");
    printf("*        1+3sin(|1-x|) при 0<=x<=2.5             *\n");
    printf("*        x^7 при x<0                             *\n");
    printf("* Автор: Бережной П.А., группа бИД-261           *\n");
    printf("**************************************************\n");
}

/*
 * Вычисляет функцию Y(x) = |sin^2(x) - 0.25*cos^3(x)|.
 * Параметры: x - аргумент.
 * Возвращает: значение функции.
 */
double calc_func_y(double x) {
    double sin_val = sin(x);
    double cos_val = cos(x);
    return fabs(sin_val * sin_val - 0.25 * cos_val * cos_val * cos_val);
}

/*
 * Вычисляет кусочно-заданную функцию V(x).
 * Параметры: x - аргумент.
 * Возвращает: значение функции.
 */
double calc_func_v(double x) {
    if (x > LIM_X_V) {
        return 4.0 * log(COEF_23 * x - 1.0);
    }
    else if (x >= 0.0) {
        return 1.0 + 3.0 * sin(fabs(1.0 - x));
    }
    else {
        return pow(x, 7.0);
    }
}

/*
 * Проверяет допустимость аргумента x.
 * Параметры: x - аргумент.
 * Возвращает: 1 если допустим, 0 иначе.
 */
int check_validity(double x) {
    if (x != x) return 0; /* проверка на NaN без isnan */
    return 1;
}

/*
 * Проверяет, принадлежит ли точка x промежутку заданного типа.
 * Параметры: x - точка, start/end - границы, type - тип промежутка (1-4).
 * Возвращает: 1 если принадлежит, 0 иначе.
 */
int is_point_in_interval(double x, double start, double end, int type) {
    double eps = EPS * (fabs(start) + fabs(end) + 1);
    int left_ok = (type == 1 || type == 4) ? (x >= start - eps) : (x > start + eps);
    int right_ok = (type == 1 || type == 3) ? (x <= end + eps) : (x < end - eps);
    return left_ok && right_ok;
}

/*
 * Генерирует массив точек на заданном промежутке.
 * Параметры: start/end - границы, step - шаг, type - тип, points - массив.
 * Возвращает: количество сгенерированных точек.
 */
int generate_points(double start, double end, double step, int type, double* points) {
    int i, count = 0;
    int total_steps = (int)((end - start) / step + EPS) + 1;
    for (i = 0; i < total_steps; i++) {
        double current_x = start + i * step;
        if (is_point_in_interval(current_x, start, end, type)) {
            if (count < MAX_POINTS) {
                points[count++] = current_x;
            }
        }
    }
    return count;
}

/*
 * Выводит таблицу значений функции.
 * Параметры: func_num - номер функции (1 или 2), points - массив x, count - количество.
 */
void print_table(int func_num, double* points, int count) {
    int i;
    double res;
    printf("\nТаблица значений %s\n", (func_num == 1) ? "Y(x)" : "V(x)");
    printf("%14s %15s\n", "x", (func_num == 1) ? "Y(x)" : "V(x)");
    for (i = 0; i < count; i++) {
        res = (func_num == 1) ? calc_func_y(points[i]) : calc_func_v(points[i]);
        printf("%14.10g %15.6g\n", points[i], res);
    }
}

/*
 * Строит текстовый график функции в консоли.
 * Параметры: func_num - номер функции, points - массив x, count - количество.
 */
void draw_graph(int func_num, double* points, int count) {
    int i, col, point_col, axis_col;
    double values_arr[MAX_POINTS];
    double y_min = 0.0, y_max = 0.0;

    for (i = 0; i < count; i++) {
        values_arr[i] = (func_num == 1) ? calc_func_y(points[i]) : calc_func_v(points[i]);
        if (i == 0 || values_arr[i] < y_min) y_min = values_arr[i];
        if (i == 0 || values_arr[i] > y_max) y_max = values_arr[i];
    }

    if (y_min > 0) y_min = 0;
    if (y_max < 0) y_max = 0;

    if (y_min <= 0 && y_max >= 0 && y_max > y_min) {
        axis_col = (int)((0 - y_min) / (y_max - y_min) * (GRAPH_WIDTH - 1) + 0.5);
    }
    else {
        axis_col = -1;
    }

    printf("\nГрафик %s: y от %g до %g\n\n", (func_num == 1) ? "Y(x)" : "V(x)", y_min, y_max);

    for (i = 0; i < count; i++) {
        if (y_max > y_min) {
            point_col = (int)((values_arr[i] - y_min) / (y_max - y_min) * (GRAPH_WIDTH - 1) + 0.5);
        }
        else {
            point_col = GRAPH_WIDTH / 2;
        }
        printf("%14.10g :", points[i]);
        for (col = 0; col < GRAPH_WIDTH; col++) {
            if (col == point_col) {
                putchar('*');
            }
            else if (col == axis_col) {
                putchar('|');
            }
            else {
                putchar(' ');
            }
        }
        printf("\n");
    }
}