/**
 * Incomplete program to multiply a matrix times a matrix using both
 * MPI to distribute the computation among nodes and OMP
 * to distribute the computation among threads.
 */

#include "mpi.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/times.h>
#include <omp.h>
#define min(x, y) ((x) < (y) ? (x) : (y))

#include "mat.h"

int main(int argc, char *argv[])
{
    int nrows, ncols;
    double *aa;  /* the A matrix */
    double *bb;  /* the B matrix */
    double *cc1; /* A x B computed using the omp-mpi code you write */
    double *cc2; /* A x B computed using the conventional algorithm */
    int myid, numprocs;
    double starttime, endtime;
    MPI_Status status;

    /* insert other global variables here */
    int i, j, k;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myid);
    if (argc > 1)
    {
        // Get the matrix size from the command line
        nrows = atoi(argv[1]);
        ncols = nrows;

        // If we are on the controller/main process
        if (myid == 0)
        {
            // Controller Code goes here
            aa = gen_matrix(nrows, ncols);
            bb = gen_matrix(ncols, nrows);
            cc1 = malloc(sizeof(double) * nrows * nrows);
            // cc2 = malloc(sizeof(double) * nrows * nrows);
            // Start the timer for the OMP MPI matrix multiplication
            starttime = MPI_Wtime();
/* Insert your controller code here to store the product into cc1 */
// Start OpenMP parallel block.
#pragma omp parallel shared(aa, bb, cc1, nrows) private(i, j, k)
            {
                // Get the thread ID and total number of threads
                int threadId = omp_get_thread_num();
                int numthreads = omp_get_num_threads();
                // Divide the total num of rows by threads to get number of rows each thread is responsible for
                int rowsPerThread = nrows / numthreads;
                int rowStart = threadId * rowsPerThread;
                int rowEnd = rowStart + rowsPerThread;

                // Compute the product of the matrix for each thread block
                for (i = rowStart; i < rowEnd; i++)
                {
                    for (j = 0; j < nrows; j++)
                    {
                        double sum = 0.0;
                        for (k = 0; k < ncols; k++)
                        {
                            sum += aa[i * ncols + k] * bb[k * nrows + j];
                        }
                        // Store the result in the product matrix
                        cc1[i * nrows + j] = sum;
                    }
                }
            }
            endtime = MPI_Wtime();
            printf("MPI Time: %f\n", (endtime - starttime));
            // Do normal matrix multiplication and compare them
            cc2 = malloc(sizeof(double) * nrows * nrows);
            mmult(cc2, aa, nrows, ncols, bb, ncols, nrows);
            compare_matrices(cc2, cc1, nrows, nrows);
        }
        else
        {
            // Worker code goes here
            // Allocate memory for the matrices on each worker process
            aa = malloc(sizeof(double) * nrows * ncols);
            bb = malloc(sizeof(double) * ncols * nrows);
            cc1 = malloc(sizeof(double) * nrows * nrows);
            // Receive message from master process with data for matrix B
            MPI_Recv(bb, ncols * nrows, MPI_DOUBLE, 0, MPI_ANY_TAG, MPI_COMM_WORLD, &status);

            // Divide the total num of rows by processes to get number of rows each worker must compute
            int rowsPerWorker = nrows / numprocs;
            int rowStart = rowsPerWorker * myid;
            int rowEnd = rowStart + rowsPerWorker;

            // Compute the product of the matrix for each worker
            for (i = rowStart; i < rowEnd; i++)
            {
                for (j = 0; j < nrows; j++)
                {
                    double sum = 0.0;
                    for (k = 0; k < ncols; k++)
                    {
                        sum += aa[i * ncols + k] * bb[k * nrows + j];
                    }
                    // Store the result in the product matrix
                    cc1[i * nrows + j] = sum;
                }
            }
            // Send the computed cc1 matrix from worker to main process
            MPI_Send(cc1 + rowStart * nrows, rowsPerWorker * nrows, MPI_DOUBLE, 0, myid, MPI_COMM_WORLD);
        }
    }
    else
    {
        fprintf(stderr, "Usage matrix_times_vector <size>\n");
    }
    MPI_Finalize();
    return 0;
}
