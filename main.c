#include <stdio.h>
#include <stdlib.h>
#include <math.h>

//--------------------------------- Прототипи функцій --------------------------------
double f(double x);
double df(double x);
void print_function_table(double X1, double delta, unsigned int N);
void print_derivative_table(double X1, double delta, unsigned int N);

//--------------------------------- Головна функція ----------------------------------
int main()
{
    int choice;
    double X1, X2, delta;
    unsigned int N;

    printf("=====================================================\n");
    printf("   Lab 3 (Part 1): Function and Derivative Analysis  \n");
    printf("=====================================================\n");

    // Валідація вибору режиму введення через цикл do...while
    do {
        printf("\nChoose the input method:\n");
        printf("1 - Enter X1, X2, N (number of points)\n");
        printf("2 - Enter X1, X2, delta (step)\n");
        printf("Your choice (1 or 2): ");
        scanf("%d", &choice);

        if (choice != 1 && choice != 2) {
            printf("Error! Please enter 1 or 2.\n");
        }
    } while (choice != 1 && choice != 2);

    // Введення та валідація границь інтервалу [X1, X2]
    do {
        printf("\nEnter start value X1: ");
        scanf("%lf", &X1);
        printf("Enter end value X2: ");
        scanf("%lf", &X2);

        if (X1 >= X2) {
            printf("Error! X1 must be strictly less than X2. Try again.\n");
        }
    } while (X1 >= X2);

    // Обробка обраного способу задання сітки
    if (choice == 1)
    {
        do {
            printf("Enter number of points N (N >= 2): ");
            scanf("%u", &N);

            if (N < 2) {
                printf("Error! N must be at least 2.\n");
            }
        } while (N < 2);

        delta = (X2 - X1) / (double)(N - 1);
    }
    else
    {
        do {
            printf("Enter step delta (0 < delta <= %.4lf): ", X2 - X1);
            scanf("%lf", &delta);

            if (delta <= 0.0 || delta > (X2 - X1)) {
                printf("Error! Invalid step value.\n");
            }
        } while (delta <= 0.0 || delta > (X2 - X1));

        N = (unsigned int)((X2 - X1) / delta) + 1;
    }

    // Виведення введених початкових даних (п. 4 завдання)
    printf("\n-----------------------------------------------------\n");
    printf("Initial parameters:\n");
    printf("X1    = %.4lf\n", X1);
    printf("X2    = %.4lf\n", X2);
    printf("delta = %.4lf\n", delta);
    printf("N     = %u\n", N);
    printf("-----------------------------------------------------\n");

    // Виклик власних функцій для побудови таблиць (п. 6 завдання)
    print_function_table(X1, delta, N);
    print_derivative_table(X1, delta, N);

    return 0;
}

//---------------------------- Опис математичних функцій -----------------------------

/*
 * Досліджувана функція f(x) (замініть на формулу вашого варіанта з табл. 1 ЛР 1)
 */
double f(double x)
{
    return (x + 100.0) * sin(x / 5.0) - 5.0 * (x - 10.0) - 2100.0;
}

/*
 * Перша похідна функції f'(x) (замініть на похідну вашого варіанта)
 */
double df(double x)
{
    return sin(x / 5.0) + ((x + 100.0) / 5.0) * cos(x / 5.0) - 5.0;
}

//---------------------------- Опис функцій виводу таблиць ---------------------------

void print_function_table(double X1, double delta, unsigned int N)
{
    unsigned int i;
    double x;

    printf("\nFUNCTION VALUES TABLE f(x)\n");
    printf("+------+--------------+-------------------+\n");
    printf("|  No. |      x       |       f(x)        |\n");
    printf("+------+--------------+-------------------+\n");

    for (i = 0; i < N; i++)
    {
        x = X1 + i * delta;
        printf("| %4u | %12.4lf | %17.6lf |\n", i + 1, x, f(x));
    }

    printf("+------+--------------+-------------------+\n");
}

void print_derivative_table(double X1, double delta, unsigned int N)
{
    unsigned int i;
    double x;

    printf("\nDERIVATIVE VALUES TABLE f'(x)\n");
    printf("+------+--------------+-------------------+\n");
    printf("|  No. |      x       |      f'(x)        |\n");
    printf("+------+--------------+-------------------+\n");

    for (i = 0; i < N; i++)
    {
        x = X1 + i * delta;
        printf("| %4u | %12.4lf | %17.6lf |\n", i + 1, x, df(x));
    }

    printf("+------+--------------+-------------------+\n");
}
