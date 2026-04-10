#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

void read_data(int *n, double **A, double **x) {
    if (scanf("%d", n) != 1) return;
    *A = (double *)malloc((*n) * (*n) * sizeof(double));
    *x = (double *)malloc((*n) * sizeof(double));
    
    for (int i = 0; i < (*n) * (*n); i++) {
        scanf("%lf,", &(*A)[i]);
    }
    for (int i = 0; i < (*n); i++) {
        scanf("%lf,", &(*x)[i]);
    }
}

void mat_vec_mult_seq(int n, double *A, double *x, double *y) {
    for (int i = 0; i < n; i++) {
        y[i] = 0.0;
        for (int j = 0; j < n; j++) {
            y[i] += A[i * n + j] * x[j];
        }
    }
}

void verify_results(int n, double *y_parallel, double *y_seq) {
    double error = 0.0;
    for (int i = 0; i < n; i++) {
        error += fabs(y_parallel[i] - y_seq[i]);
    }
    if (error < 1e-7) printf("Validación Exitosa. Error: %e\n", error);
    else printf("Error en validación: %e\n", error);
}

int main() {
    int n;
    double *A = NULL, *x = NULL, *y = NULL, *y_ref = NULL;
    
    read_data(&n, &A, &x);
    if (!A || !x) {
        fprintf(stderr, "Error leyendo datos.\n");
        return 1;
    }

    y = (double *)malloc(n * sizeof(double));
    y_ref = (double *)malloc(n * sizeof(double));
    
    // OpenMP paralelo
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        y[i] = 0.0;
        for (int j = 0; j < n; j++) {
            y[i] += A[i * n + j] * x[j];
        }
    }
    
    // Validación
    mat_vec_mult_seq(n, A, x, y_ref);
    verify_results(n, y, y_ref);
    
    free(A); free(x); free(y); free(y_ref);
    return 0;
}
