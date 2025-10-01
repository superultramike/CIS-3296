#include <stdio.h>
#include <stdlib.h>
#include <time.h>
# include <math.h>
#include "mat.h"

double long getTime(double *a, double *b, double *c, int size);

int main(void)
{
    double *a;
    double *b;
    double *c;
    int size;
    double long time;
    FILE *fptr;
    fptr= fopen("Lab 5 Matrix Data.csv", "a");
    fprintf(fptr,"size, seconds, milliseconds\n");
    // Loop through matrices the increase in size by 100 each loop
    // https://stackoverflow.com/questions/2128728/allocate-matrix-in-c
    for (size = 100; size <= 1500; size += 100)
    {
        // Allocate emmory for each matrix
        a = (double *)malloc(size * size * sizeof(double));
        b = (double *)malloc(size * size * sizeof(double));
        c = (double *)malloc(size * size * sizeof(double));

        // Fill each matrix with random numbers (1 - 100)
        for (int i = 0; i < size; i++)
        {
            for (int j = 0; j < size; j++)
            {
                a[i * size + j] = (rand() % 100) + 1;
            }
        }

        time = getTime(a, b, c, size);

        printf("Matrix Size: %d", size);
        printf(" Computing Time: %Lf seconds or %Lf miliseconds\n", time, time*100.0);
        fprintf(fptr,"%d, %Lf, %Lf\n", size, time, time*100);
    }
    fprintf(fptr,"\n\n");
    fclose(fptr);
}

// Get the time it takes for the matrix multiplication to complete
// https://www.geeksforgeeks.org/how-to-measure-time-taken-by-a-program-in-c/
double long getTime(double *a, double *b, double *c, int size)
{
    // Return type of clock()
    //clock_t start;
    //clock_t stop;
    double long time;
    struct timespec start;
    struct timespec stop; 
    clock_gettime(CLOCK_REALTIME, &start);

    // Start the clock, do the multiplication then stop the clock
    //start = clock();
    mmult(c, a, size, size, b, size, size);
    clock_gettime(CLOCK_REALTIME, &stop);
    long seconds = stop.tv_sec - start.tv_sec;
    long nanoseconds = stop.tv_nsec - start.tv_nsec;
    time =(double long) (seconds + nanoseconds*pow(10, -9));
    //stop = clock();
    //time = ((double)(stop - start)) / (double) CLOCKS_PER_SEC;

    return time;
}

