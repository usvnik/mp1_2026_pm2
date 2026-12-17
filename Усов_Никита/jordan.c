#include <math.h>
#include "jordan.h"

int gauss(double** A, int n, double* x) {
    for (int i = 0; i < n; i++) {
        int max = i;

        for (int j = i + 1; j < n; j++) {
            if (fabs(A[j][i]) > fabs(A[max][i])) {
                max = j;
            }
        }

        if (fabs(A[max][i]) < EPS) {
            return 0;
        }

        if (max != i) {
            double* temp = A[i];
            A[i] = A[max];
            A[max] = temp;
        }

        for (int j = i + 1; j < n; j++) {
            double k = A[j][i] / A[i][i];
            A[j][i] = 0;

            for (int c = i + 1; c <= n; c++) {
                A[j][c] -= k * A[i][c];
            }
        }
    }

    for (int i = n - 1; i >= 0; i--) {
        double s = 0;

        for (int j = i + 1; j < n; j++) {
            s += A[i][j] * x[j];
        }

        x[i] = (A[i][n] - s) / A[i][i];
    }

    return 1;
}
