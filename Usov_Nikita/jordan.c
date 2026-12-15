#include <stdio.h>
#include <math.h>
#include "jordan.h"
#include "matrix.h"

int jordan(double** A, int n, int* st) {
    int rank = 0;

    for (int col = 0; col < n && rank < n; col++) {
        int p = rank;

        for (int i = rank + 1; i < n; i++) {
            if (fabs(A[i][col]) > fabs(A[p][col])) {
                p = i;
            }
        }

        if (fabs(A[p][col]) < EPS) {
            continue;
        }

        if (p != rank) {
            double* temp = A[rank];
            A[rank] = A[p];
            A[p] = temp;
        }

        double d = A[rank][col];

        for (int j = col; j <= n; j++) {
            A[rank][j] /= d;
        }

        for (int i = rank + 1; i < n; i++) {
            double k = A[i][col];

            for (int j = col; j <= n; j++) {
                A[i][j] -= k * A[rank][j];
            }
        }

        st[rank] = col;
        rank++;
    }

    for (int i = rank - 1; i >= 0; i--) {
        int col = st[i];

        for (int j = i - 1; j >= 0; j--) {
            double k = A[j][col];

            for (int c = col; c <= n; c++) {
                A[j][c] -= k * A[i][c];
            }
        }
    }

    return rank;
}

int op(int* st, int rank, int col) {
    for (int i = 0; i < rank; i++) {
        if (st[i] == col) {
            return 1;
        }
    }

    return 0;
}

void proverka(double** B, double* x, int n) {
    int ok = 1;

    for (int i = 0; i < n; i++) {
        double s = 0;

        for (int j = 0; j < n; j++) {
            s += B[i][j] * x[j];
        }

        if (fabs(s - B[i][n]) > EPS * (1 + fabs(B[i][n]))) {
            ok = 0;
            break;
        }
    }

    printf("Проверка: %s\\n", ok ? "верно" : "ошибка");
}
