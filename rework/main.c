#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include <math.h>
#include <time.h>
#include "matrix.h"
#include "jordan.h"

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand((unsigned int)time(NULL));

    int n, ch, tip;

    while (1) {
        printf("\n1. Решить систему\n");
        printf("0. Выход\n");
        printf("Выбор: ");

        if (!vvod(&ch)) {
            break;
        }

        switch (ch) {
        case 1: {
            printf("Количество неизвестных: ");

            if (!vvod(&n)) {
                return 0;
            }

            if (n < 1 || n > 100) {
                printf("Неверный размер.\n");
                break;
            }

            double** A = sozdat(n);
            double** B = sozdat(n);

            if (A == NULL || B == NULL) {
                printf("Ошибка выделения памяти.\n");
                ochistit(A, n);
                ochistit(B, n);
                break;
            }

            int* st = (int*)malloc(n * sizeof(int));
            double* x = (double*)calloc(n, sizeof(double));

            if (st == NULL || x == NULL) {
                printf("Ошибка выделения памяти.\n");
                ochistit(A, n);
                ochistit(B, n);
                free(st);
                free(x);
                break;
            }

            printf("\n1. Ввести матрицу вручную\n");
            printf("2. Сгенерировать случайную матрицу\n");
            printf("0. Назад\n");
            printf("Выбор: ");

            if (!vvod(&tip)) {
                ochistit(A, n);
                ochistit(B, n);
                free(st);
                free(x);
                return 0;
            }

            if (tip == 1) {
                printf("Введите строки расширенной матрицы.\n");

                for (int i = 0; i < n; i++) {
                    printf("Строка %d: ", i + 1);

                    for (int j = 0; j <= n; j++) {
                        int a;

                        if (!vvod(&a)) {
                            ochistit(A, n);
                            ochistit(B, n);
                            free(st);
                            free(x);
                            return 0;
                        }

                        A[i][j] = a;
                        B[i][j] = a;
                    }

                    while (getchar() != '\n' && !feof(stdin));
                }
            }
            else if (tip == 2) {
                int a, b;

                printf("Нижняя граница: ");
                if (!vvod(&a)) {
                    ochistit(A, n);
                    ochistit(B, n);
                    free(st);
                    free(x);
                    return 0;
                }

                printf("Верхняя граница: ");
                if (!vvod(&b)) {
                    ochistit(A, n);
                    ochistit(B, n);
                    free(st);
                    free(x);
                    return 0;
                }

                if (a > b || a < -100000 || b > 100000) {
                    printf("Некорректные границы.\n");
                    ochistit(A, n);
                    ochistit(B, n);
                    free(st);
                    free(x);
                    break;
                }

                generaciya(A, n, a, b);

                for (int i = 0; i < n; i++) {
                    for (int j = 0; j <= n; j++) {
                        B[i][j] = A[i][j];
                    }
                }
            }
            else if (tip == 0) {
                ochistit(A, n);
                ochistit(B, n);
                free(st);
                free(x);
                break;
            }
            else {
                printf("Неверная команда.\n");
                ochistit(A, n);
                ochistit(B, n);
                free(st);
                free(x);
                break;
            }

            printf("\nИсходная матрица:\n");
            vivod(A, n);

            int rank = jordan(A, n, st);
            int net = 0;

            for (int i = 0; i < n; i++) {
                int zero = 1;

                for (int j = 0; j < n; j++) {
                    if (fabs(A[i][j]) > EPS) {
                        zero = 0;
                        break;
                    }
                }

                if (zero && fabs(A[i][n]) > EPS) {
                    net = 1;
                    break;
                }
            }

            if (net) {
                printf("\nСистема не имеет решений.\n");
            }
            else if (rank == n) {
                printf("\nЕдинственное решение:\n");

                for (int i = 0; i < rank; i++) {
                    x[st[i]] = A[i][n];
                }

                for (int i = 0; i < n; i++) {
                    printf("x%d = % .6lf\n", i + 1, x[i]);
                }

                proverka(B, x, n);
            }
            else {
                printf("\nБесконечно много решений.\n");
                printf("Общее решение:\n");

                int t = 0;

                for (int j = 0; j < n; j++) {
                    if (!op(st, rank, j)) {
                        printf("x%d = t%d\n", j + 1, ++t);
                    }
                }

                for (int i = 0; i < rank; i++) {
                    int col = st[i];

                    printf("x%d = % .6lf", col + 1, A[i][n]);

                    int k = 0;

                    for (int j = 0; j < n; j++) {
                        if (!op(st, rank, j)) {
                            k++;

                            if (fabs(A[i][j]) > EPS) {
                                if (A[i][j] > 0) {
                                    printf(" - %.6lf*t%d", A[i][j], k);
                                }
                                else {
                                    printf(" + %.6lf*t%d", -A[i][j], k);
                                }
                            }
                        }
                    }

                    printf("\n");
                    x[col] = A[i][n];
                }

                printf("\nЧастное решение при свободных переменных, равных нулю:\n");

                for (int i = 0; i < n; i++) {
                    printf("x%d = % .6lf\n", i + 1, x[i]);
                }

                proverka(B, x, n);
            }

            ochistit(A, n);
            ochistit(B, n);
            free(st);
            free(x);

            printf("\nПамять освобождена.\n");
            break;
        }

        case 0:
            return 0;

        default:
            printf("Неверная команда.\n");
            break;
        }
    }

    return 0;
}