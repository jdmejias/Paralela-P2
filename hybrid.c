#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>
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

int main(int argc, char *argv[]) {
    int rank, size, n;
    double *A = NULL, *x = NULL, *y = NULL, *y_ref = NULL;
    double *local_A = NULL, *local_y = NULL;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        read_data(&n, &A, &x);
        if (!A || !x) n = 0;
        y = (double *)malloc(n * sizeof(double));
        y_ref = (double *)malloc(n * sizeof(double));
    }

    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (n == 0) {
        MPI_Finalize();
        return 1;
    }

    if (rank != 0) {
        x = (double *)malloc(n * sizeof(double));
    }
    
    MPI_Bcast(x, n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    int local_n = n / size;
    local_A = (double *)malloc(local_n * n * sizeof(double));
    local_y = (double *)malloc(local_n * sizeof(double));

    MPI_Scatter(A, local_n * n, MPI_DOUBLE, local_A, local_n * n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    #pragma omp parallel for
    for (int i = 0; i < local_n; i++) {
        local_y[i] = 0.0;
        for (int j = 0; j < n; j++) {
            local_y[i] += local_A[i * n + j] * x[j];
        }
    }

    MPI_Gather(local_y, local_n, MPI_DOUBLE, y, local_n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        mat_vec_mult_seq(n, A, x, y_ref);
        verify_results(n, y, y_ref);
        free(A); free(y); free(y_ref);
    }

    free(x); free(local_A); free(local_y);
    MPI_Finalize();
    return 0;
}
