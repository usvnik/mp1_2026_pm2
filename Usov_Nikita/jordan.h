#ifndef JORDAN_H
#define JORDAN_H

#define EPS 0.000000001

int jordan(double** A, int n, int* st);
int oporn(int* st, int rank, int col);
void proverka(double** B, double* x, int n);

#endif
