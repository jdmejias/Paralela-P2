CC = gcc
MPICC = mpicc
CFLAGS = -Wall -O2
OMPFLAGS = -fopenmp

all: seq omp mpi hybrid

seq: seq.c
	$(CC) $(CFLAGS) -o seq seq.c

omp: omp.c
	$(CC) $(CFLAGS) $(OMPFLAGS) -o omp omp.c

mpi: mpi.c
	$(MPICC) $(CFLAGS) -o mpi mpi.c

hybrid: hybrid.c
	$(MPICC) $(CFLAGS) $(OMPFLAGS) -o hybrid hybrid.c

clean:
	rm -f seq omp mpi hybrid seq.exe omp.exe mpi.exe hybrid.exe
