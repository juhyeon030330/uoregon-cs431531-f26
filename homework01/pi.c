#include <stdlib.h> 
#include <stdio.h>
#include <math.h>
#include <omp.h>
#include "common.h"
#include <inttypes.h>
#include <time.h>


#define PI 3.1415926535


void usage(int argc, char** argv);
double calcPi_Serial(int num_steps);
double calcPi_P2(int num_steps);

double calcPi_P1_critical(int num_steps);
double calcPi_P1_atomic(int num_steps);
double calcPi_P1_reduction(int num_steps);


int main(int argc, char** argv)
{
    // get input values
    uint32_t num_steps = 100000;
    if(argc > 1) {
        num_steps = atoi(argv[1]);
    } else {
        usage(argc, argv);
        printf("using %"PRIu32"\n", num_steps);
    }
    fprintf(stdout, "The first 10 digits of Pi are %0.10f\n", PI);


    // set up timer
    uint64_t start_t;
    uint64_t end_t;
    InitTSC();


    // calculate in serial 
    start_t = ReadTSC();
    double Pi0 = calcPi_Serial(num_steps);
    end_t = ReadTSC();
    printf("Time to calculate Pi serially with %"PRIu32" steps is: %g (serial)\n",
           num_steps, ElapsedTime(end_t - start_t));
    printf("Pi is %0.10f\n", Pi0);
    
    // calculate in parallel with integration (critical)
    start_t = ReadTSC();
    double Pi1 = calcPi_P1_critical(num_steps);
    end_t = ReadTSC();
    printf("Time to calculate Pi in // with %"PRIu32" steps is: %g (integration + critical)\n",
           num_steps, ElapsedTime(end_t - start_t));
    printf("Pi is %0.10f\n", Pi1);


    // calculate in parallel with integration (atomic)
    start_t = ReadTSC();
    double Pi1_1 = calcPi_P1_atomic(num_steps);
    end_t = ReadTSC();
    printf("Time to calculate Pi in // with %"PRIu32" steps is: %g (integration + atomic)\n",
           num_steps, ElapsedTime(end_t - start_t));
    printf("Pi is %0.10f\n", Pi1_1);


    // calculate in parallel with integration (reduction)
    start_t = ReadTSC();
    double Pi1_2 = calcPi_P1_reduction(num_steps);
    end_t = ReadTSC();
    printf("Time to calculate Pi in // with %"PRIu32" steps is: %g (integration + reduction)\n",
           num_steps, ElapsedTime(end_t - start_t));
    printf("Pi is %0.10f\n", Pi1_2);


    // calculate in parallel with Monte Carlo
    start_t = ReadTSC();
    double Pi2 = calcPi_P2(num_steps);
    end_t = ReadTSC();
    printf("Time to calculate Pi in // with %"PRIu32" guesses is: %g (monte_carlo + reduction)\n",
           num_steps, ElapsedTime(end_t - start_t));
    printf("Pi is %0.10f\n", Pi2);

    printf("Max threads configured: %d\n", omp_get_max_threads());
    return 0;
}


void usage(int argc, char** argv)
{
    fprintf(stdout, "usage: %s <# steps>\n", argv[0]);
}

double calcPi_Serial(int num_steps)
{
    double pi = 0.0;
    double dx = 2.0 / num_steps;
    for (int i = 0; i <= num_steps; i++) {
        double x = -1.0 + i * dx;
        pi += dx * sqrt(1.0 - x * x);
    }
    pi *= 2;
    return pi;
}

double calcPi_P1_critical(int num_steps)
{
    double pi = 0.0;
    double dx = 2.0 / num_steps;
    #pragma omp parallel for
    for (int i = 0; i <= num_steps; i++) {
        double x = -1.0 + i * dx;
        double area = dx * sqrt(1.0 - x * x);
        #pragma omp critical
        pi += area;
    }
    pi *= 2;
    return pi;
}

double calcPi_P1_atomic(int num_steps)
{
    double pi = 0.0;
    double dx = 2.0 / num_steps;
    #pragma omp parallel for
    for (int i = 0; i <= num_steps; i++) {
        double x = -1.0 + i * dx;
        double area = dx * sqrt(1.0 - x * x);
        #pragma omp atomic
        pi += area;
    }
    pi *= 2;
    return pi;
}

double calcPi_P1_reduction(int num_steps)
{
    double pi = 0.0;
    double dx = 2.0 / num_steps;
    #pragma omp parallel for reduction(+:pi)
    for (int i = 0; i <= num_steps; i++) {
        double x = -1.0 + i * dx;
        pi += dx * sqrt(1.0 - x * x);
    }
    pi *= 2;
    return pi;
}

double calcPi_P2(int num_steps)
{
    uint64_t count = 0;
    #pragma omp parallel reduction(+:count)
    {
        unsigned int seed = ReadTSC();
        #pragma omp for
        for (uint64_t i = 0; i < num_steps; i++) {
            double x = (double)rand_r(&seed) / RAND_MAX;
            double y = (double)rand_r(&seed) / RAND_MAX;
            if ((x * x + y * y) <= 1.0) count++;
        }
    }
    return 4.0 * count / num_steps;
}
