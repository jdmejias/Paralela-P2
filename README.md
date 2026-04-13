# Parallel Matrix-Vector Multiplication

This project implements a Matrix-Vector multiplication algorithm using different parallel programming paradigms to compare their performance and complexity.

## Project Structure

The repository contains four distinct implementations of the same problem:

-   **`seq.c`**: Sequential implementation. Serves as the "Golden Reference" to validate the correctness of parallel versions.
-   **`omp.c`**: Parallel implementation using **OpenMP**. Utilizes shared memory and multi-threading on a single node.
-   **`mpi.c`**: Parallel implementation using **MPI (Message Passing Interface)**. Uses collective operations (`MPI_Scatter`, `MPI_Bcast`, `MPI_Gather`) for distributed memory systems.
-   **`hybrid.c`**: **Hybrid (MPI + OpenMP)** implementation. Combines the scalability of MPI across nodes with the local efficiency of OpenMP threads within each node.

## Requirements

To compile and run this project, you need:
-   A C compiler (`gcc`).
-   An MPI implementation (e.g., OpenMPI, MPICH, MS-MPI).
-   OpenMP support (usually included with modern `gcc`).
-   `make` utility.

## Building the Project

Use the provided `Makefile` to compile all versions at once:

```bash
make all
```

To clean the binaries:

```bash
make clean
```

## How to Run

### 1. Sequential Version
```bash
./seq
```

### 2. OpenMP Version
You can specify the number of threads using the `OMP_NUM_THREADS` environment variable:
```bash
# On Linux/macOS
OMP_NUM_THREADS=4 ./omp

# On Windows (PowerShell)
$env:OMP_NUM_THREADS=4; ./omp
```

### 3. MPI Version
Execute using `mpirun` or `mpiexec`:
```bash
mpirun -np 4 ./mpi
```
*(Replace `4` with the desired number of processes)*

### 4. Hybrid Version
Requires both setting the number of threads and running with MPI:
```bash
# Example: 2 MPI processes, each with 2 OpenMP threads
export OMP_NUM_THREADS=2
mpirun -np 2 ./hybrid
```

## Files Info
- **`data.csv`**: Contains sample matrix/vector data used for validation or testing.
- **`TeamNo1-DR2.md`**: A detailed comparative essay analyzing the performance and experience of developing these different versions.
