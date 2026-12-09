#include <stdio.h>
#include <math.h>
#include "jordan.h"
#include "matrix.h"


int jordan(double** A, int n, int* st) {
    int row = 0;

    for (int col = 0; col < n && row < n; col++) {
        int p = -1;

        /*for (int i = row; i < n; i++) {
            if (fabs(A[i][col] - 1.0) < EPS) {
                p = i;
                break;
            }
        }*/

        int ed = 1;

        if (p == -1) {
            ed = 0;

            for (int i = row; i < n; i++) {
                if (fabs(A[i][col]) > EPS) {
                    p = i;
                    break;
                }
            }
        }

        if (p == -1) {
            continue;
        }

        if (p != row) {
            double* temp = A[row];
            A[row] = A[p];
            A[p] = temp;
        }

        if (!ed) {
            double d = A[row][col];

            for (int j = 0; j <= n; j++) {
                A[row][j] /= d;
            }
        }

        for (int i = col + 1; i < n; i++) {
                double k = A[i][col];

                for (int j = col; j <= n; j++) {
                    A[i][j] -= k * A[row][j];
                }
        }

        st[row] = col;
        row++;

        printf("Шаг %d:\n", row);
        vivod(A, n);
    }

    //return row;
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
    printf("\nПроверка решения:\n");
    double max = 0.0;
    for (int i = 0; i < n; i++) {
        double s = 0;

        /*       printf("%d) ", i + 1);

               for (int j = 0; j < n; j++) {
                   if (j > 0) {
                       if (B[i][j] >= 0) {
                           printf(" + ");
                       }
                       else {
                           printf(" - ");
                       }
                   }
                   else if (B[i][j] < 0) {
                       printf("-");
                   }*/

                   //printf("%.2lf * (%.2lf)", fabs(B[i][j]), x[j]);
        for (int j = 0; j < n; j++)
            s += B[i][j] * x[j];
        s -= B[i][n];

        if (s > max)
            s = max;
    }
    printf("= %.15f\n", max);
        //for (int j = 0; j < n; j++) {
        //    double a = B[i][j] * x[j];

        //    if (j > 0) {
        //        if (a >= 0) {
        //            printf(" + ");
        //        }
        //        else {
        //            printf(" - ");
        //        }
        //    }
        //    else if (a < 0) {
        //        printf("-");
        //    }

        //    printf("%.2lf", fabs(a));
        //}

        //printf("= %.2lf\n", s);

        //if (fabs(s - B[i][n]) <= EPS * (1 + fabs(B[i][n]))) {
        //    printf("%.2lf = %.2lf  Верно\n\n", s, B[i][n]);
        //}
        //else {
        //    printf("%.2lf != %.2lf  Ошибка\n\n", s, B[i][n]);
        //}
    //}
}