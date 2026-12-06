/*
 * Автор: Бережной П.А., группа бИД-261
 * Содержит главную функцию и реализацию курсового проекта
 * по табулированию функций Y(x) и V(x).* Y(x) = |sin^2(x) - (1/4)*cos^3(x)|
 *
 *        | 4*ln(2.3x - 1),    x > 2.5
 * V(x) = | 1 + 3*sin|1 - x|,   0 <= x <= 2.5
 *        | x^7,               x < 0
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>


#define MAX_POINTS 200      
#define GRAPH_WIDTH 60      
#define EPS 1e-9            
#define X_MAX_LIMIT 1000.0  
#define COEF_23 2.3        
#define LIM_X_V 2.5         
#define LEN_POINTS_10 10    

typedef double (*MathFunc)(double);


void print_greeting(void);
double calc_func_y(double x);
double calc_func_v(double x);
const char* check_validity(MathFunc func, double x);
double safe_calculate(MathFunc func, double x, const char** err_msg);
int is_point_in_interval(double x, double start, double end, int type);
int generate_points(double start, double end, double step, int type, double* points);
void print_table(MathFunc func, const char* func_name, double* points, int count);
void draw_graph(MathFunc func, const char* func_name, double* points, int count);

int main(void) {
    int menu_choice, interval_type, func_num, count, i;
    double arg_x, res_y, step, start, end;
    double points_arr[MAX_POINTS];
    const char* err_reason;
    const char* func_name;
    MathFunc current_func;

   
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
            current_func = (menu_choice == 1) ? calc_func_y : calc_func_v;
            func_name = (menu_choice == 1) ? "Y(x)" : "V(x)";
            printf("Введите значение x: ");
            if (scanf("%lf", &arg_x) != 1) return 1;

            res_y = safe_calculate(current_func, arg_x, &err_reason);
            if (isnan(res_y)) {
                printf("Ошибка вычисления %s: %s\n", func_name, err_reason);
            }
            else {
                printf("%s = %.6g\n", func_name, res_y);
            }
            break;

        case 3:
        case 4:
        case 5:
        case 6:
            current_func = (menu_choice == 3 || menu_choice == 5) ? calc_func_y : calc_func_v;
            func_name = (menu_choice == 3 || menu_choice == 5) ? "Y(x)" : "V(x)";

            printf("Тип промежутка (1-[a;b], 2-(a;b), 3-(a;b], 4-[a;b)): ");
            if (scanf("%d", &interval_type) != 1 || interval_type < 1 || interval_type > 4) {
                printf("Ошибка: тип промежутка от 1 до 4\n");
                break;
            }

            printf("Введите начало, конец и шаг (a b dx): ");
            if (scanf("%lf %lf %lf", &start, &end, &step) != 3) return 1;

            if (start > end || step <= 0 || (end - start) / step >= MAX_POINTS) {
                printf("Ошибка: неверные параметры промежутка\n");
                break;
            }

            count = generate_points(start, end, step, interval_type, points_arr);
            if (count == 0) {
                printf("Промежуток пуст\n");
                break;
            }

            if (menu_choice == 3 || menu_choice == 4) {
                print_table(current_func, func_name, points_arr, count);
            }
            else {
                draw_graph(current_func, func_name, points_arr, count);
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
            current_func = (func_num == 1) ? calc_func_y : calc_func_v;
            func_name = (func_num == 1) ? "Y(x)" : "V(x)";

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
                if (scanf("%d %lf %lf", &count, &start, &end) != 3 || count < 1 || count > MAX_POINTS || start > end) break;
                for (i = 0; i < count; i++) {
                    points_arr[i] = start + (end - start) * rand() / (RAND_MAX + 1.0);
                }
            }
            print_table(current_func, func_name, points_arr, count);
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

double calc_func_y(double x) {
    double sin_val = sin(x);
    double cos_val = cos(x);
    return fabs(sin_val * sin_val - 0.25 * cos_val * cos_val * cos_val);
}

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

const char* check_validity(MathFunc func, double x) {
    if (!isfinite(x)) return "Аргумент не является числом";
    if (fabs(x) > X_MAX_LIMIT) return "Аргумент выходит за пределы точности";

    (void)func; 
    return NULL;
}

double safe_calculate(MathFunc func, double x, const char** err_msg) {
    double result;
    *err_msg = check_validity(func, x);
    if (*err_msg != NULL) return NAN;

    result = func(x);
    if (!isfinite(result)) {
        *err_msg = "Результат вычислений не помещается в тип double";
        return NAN;
    }
    return result;
}

int is_point_in_interval(double x, double start, double end, int type) {
    double eps = EPS * (fabs(start) + fabs(end) + 1);
    int left_ok = (type == 1 || type == 4) ? (x >= start - eps) : (x > start + eps);
    int right_ok = (type == 1 || type == 3) ? (x <= end + eps) : (x < end - eps);
    return left_ok && right_ok;
}

int generate_points(double start, double end, double step, int type, double* points) {
    int i, count = 0;
    int total_steps = (int)((end - start) / step + EPS) + 1;

    for (i = 0; i < total_steps; i++) {
        double current_x = start + i * step;
        if (is_point_in_interval(current_x, start, end, type)) {
            points[count++] = current_x;
        }
    }
    return count;
}

void print_table(MathFunc func, const char* func_name, double* points, int count) {
    int i;
    double res;
    const char* err;

    printf("\nТаблица значений %s\n", func_name);
    printf("%10s %15s\n", "x", func_name);
    for (i = 0; i < count; i++) {
        res = safe_calculate(func, points[i], &err);
        if (isnan(res)) {
            printf("%10.4f %15s  (%s)\n", points[i], "---", err);
        }
        else {
            printf("%10.4f %15.6g\n", points[i], res);
        }
    }
}


void draw_graph(MathFunc func, const char* func_name, double* points, int count) {
    int i, col, point_col, axis_col;
    int is_found = 0;
    double res, y_min = 0.0, y_max = 0.0;
    const char* err;

    for (i = 0; i < count; i++) {
        res = safe_calculate(func, points[i], &err);
        if (isnan(res)) continue;
        if (!is_found || res < y_min) y_min = res;
        if (!is_found || res > y_max) y_max = res;
        is_found = 1;
    }

    if (!is_found) {
        printf("Нет корректных значений для построения графика.\n");
        return;
    }

    if (y_min > 0) y_min = 0;
    if (y_max < 0) y_max = 0;

    axis_col = (y_min <= 0 && y_max >= 0 && y_max > y_min)
        ? (int)((0 - y_min) / (y_max - y_min) * (GRAPH_WIDTH - 1) + 0.5) : -1;

    printf("\nГрафик %s: y от %g до %g\n\n", func_name, y_min, y_max);

    for (i = 0; i < count; i++) {
        res = safe_calculate(func, points[i], &err);
        point_col = -1;

        if (!isnan(res)) {
            point_col = (y_max > y_min)
                ? (int)((res - y_min) / (y_max - y_min) * (GRAPH_WIDTH - 1) + 0.5)
                : GRAPH_WIDTH / 2;
        }

        printf("%10.4f :", points[i]);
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