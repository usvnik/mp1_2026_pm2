
#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include <math.h>
#include <time.h>
#include "matrix.h"
#include "jordan.h"

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    srand((unsigned int)time(NULL));

    int n, ch;

    do {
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
                ch = 0;
                break;
            }

            if (n < 1 || n > 100) {
                printf("Неверный размер.\n");
                break;
            }

            double** A = sozdat(n);
            double** B = sozdat(n);
            double* x = (double*)malloc(n * sizeof(double));

            if (A == NULL || B == NULL || x == NULL) {
                printf("Ошибка выделения памяти.\n");
                ochistit(A, n);
                ochistit(B, n);
                free(x);
                break;
            }

            int choice;

            printf("\n1. Автоматически\n");
            printf("2. Вручную\n");
            printf("Выбор: ");

            if (!vvod(&choice)) {
                ochistit(A, n);
                ochistit(B, n);
                free(x);
                ch = 0;
                break;
            }

            if (choice == 1) {
                for (int i = 0; i < n; i++) {
                    for (int j = 0; j <= n; j++) {
                        A[i][j] = rand() % 201 - 100;
                    }
                }
            }
            else if (choice == 2) {
                printf("Введите расширенную матрицу:\n");

                int ok = 1;

                for (int i = 0; i < n && ok; i++) {
                    printf("Строка %d: ", i + 1);

                    for (int j = 0; j <= n; j++) {
                        int a;

                        if (!vvod(&a)) {
                            ok = 0;
                            break;
                        }

                        A[i][j] = a;
                    }
                }

                if (!ok) {
                    ochistit(A, n);
                    ochistit(B, n);
                    free(x);
                    ch = 0;
                    break;
                }
            }
            else {
                printf("Неверный выбор.\n");
                ochistit(A, n);
                ochistit(B, n);
                free(x);
                break;
            }

            for (int i = 0; i < n; i++) {
                for (int j = 0; j <= n; j++) {
                    B[i][j] = A[i][j];
                }
            }

            printf("\nИсходная матрица:\n");
            vivod(A, n);

            if (gauss(A, n, x)) {
                printf("\nРешение:\n");

                for (int i = 0; i < n; i++) {
                    printf("x%d = %.6lf\n", i + 1, x[i]);
                }

                int ok = 1;

                for (int i = 0; i < n; i++) {
                    double sum = 0;

                    for (int j = 0; j < n; j++) {
                        sum += B[i][j] * x[j];
                    }

                    if (fabs(sum - B[i][n]) > EPS * (1 + fabs(B[i][n]))) {
                        ok = 0;
                        break;
                    }
                }

                printf("\nПроверка: %s\n", ok ? "пройдена" : "не пройдена");
            }
            else {
                printf("\nСистема не имеет единственного решения.\n");
            }

            ochistit(A, n);
            ochistit(B, n);
            free(x);
            break;
        }

        case 0:
            break;

        default:
            printf("Неверная команда.\n");
            break;
        }
    } while (ch != 0);

    return 0;
}
