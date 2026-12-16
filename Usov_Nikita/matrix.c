#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

double** sozdat(int n) {
    double** A = (double**)malloc(n * sizeof(double*));

    if (A == NULL) {
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        A[i] = (double*)malloc((n + 1) * sizeof(double));

        if (A[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(A[j]);
            }
            free(A);
            return NULL;
        }
    }

    return A;
}

void ochistit(double** A, int n) {
    if (A != NULL) {
        for (int i = 0; i < n; i++) {
            free(A[i]);
        }
        free(A);
    }
}

void vivod(double** A, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%10.4lf", A[i][j]);
        }
        printf(" | %10.4lf\n", A[i][n]);
    }
}

void generaciya(double** A, int n, int a, int b) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= n; j++) {
            A[i][j] = a + rand() % (b - a + 1);
        }
    }
}

int vvod_int(int* x) {
    int r, c;

    while (1) {
        r = scanf_s("%d", x);

        if (r == 1) {
            return 1;
        }

        if (r == EOF) {
            return 0;
        }

        printf("Ошибка ввода. Повторите: ");
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

int vvod_double(double* x) {
    int r, c;

    while (1) {
        r = scanf_s("%lf", x);

        if (r == 1) {
            return 1;
        }

        if (r == EOF) {
            return 0;
        }

        printf("Ошибка ввода. Повторите: ");
        while ((c = getchar()) != '\n' && c != EOF);
    }
}
