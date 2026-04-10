#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// 1. Lectura de datos desde archivo redirigido (CSV)
void read_data(int *n, double **A, double **x) {
    if (scanf("%d", n) != 1) return;
    *A = (double *)malloc((*n) * (*n) * sizeof(double));
    *x = (double *)malloc((*n) * sizeof(double));
    
    // Leer matriz A
    for (int i = 0; i < (*n) * (*n); i++) {
        scanf("%lf,", &(*A)[i]);
    }
    // Leer vector x
    for (int i = 0; i < (*n); i++) {
        scanf("%lf,", &(*x)[i]);
    }
}

// 2. Golden Reference (Secuencial)
void mat_vec_mult_seq(int n, double *A, double *x, double *y) {
    for (int i = 0; i < n; i++) {
        y[i] = 0.0;
        for (int j = 0; j < n; j++) {
            y[i] += A[i * n + j] * x[j];
        }
    }
}

// 3. Verificación de resultados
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
    double *A = NULL, *x = NULL, *y = NULL;
    
    read_data(&n, &A, &x);
    if (!A || !x) {
        fprintf(stderr, "Error leyendo datos.\n");
        return 1;
    }

    y = (double *)malloc(n * sizeof(double));
    
    mat_vec_mult_seq(n, A, x, y);
    printf("Cálculo secuencial finalizado.\n");
    
    free(A); free(x); free(y);
    return 0;
}
