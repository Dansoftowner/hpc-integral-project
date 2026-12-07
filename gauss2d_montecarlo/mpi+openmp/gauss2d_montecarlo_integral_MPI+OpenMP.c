#include <stdio.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <mpi.h>
#include <omp.h>

#define M_PIl   3.141592653589793238462643383279502884L
#define M_PI_2l 1.570796326794896619231321691639751442L

long double gettime()
{
    struct timespec ts;
    clock_gettime( CLOCK_MONOTONIC, &ts );
    return (long double)ts.tv_sec + (long double)ts.tv_nsec*0.000000001;
}

double gauss2d_transformed(double u, double v) {
    double tan_u = tan(u);
    double tan_v = tan(v);
    double cos_u = cos(u);
    double cos_v = cos(v);

    return exp(-(tan_u * tan_u + tan_v * tan_v)) / (cos_u * cos_u * cos_v * cos_v);
}

int main(int argc, char** argv) {
    int provided;
    MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &provided);

    int myrank, ranks;
    MPI_Comm_rank(MPI_COMM_WORLD, &myrank);
    MPI_Comm_size(MPI_COMM_WORLD, &ranks);

    if (argc < 2) {
        if (myrank == 0) {
            printf("Használat: %s <N_minták_száma>\n", argv[0]);
        }
        MPI_Finalize();
        return 1;
    }

    long long N_samples = atoll(argv[1]);

    const long double a = -M_PI_2l;
    const long double b = M_PI_2l;
    const long double area = (b - a) * (b - a);

    long long local_N = N_samples / ranks;
    if (myrank < N_samples % ranks) {
        local_N++;
    }

    unsigned int base_seed = 0;
    if (myrank == 0) {
        base_seed = time(NULL);
    }
    MPI_Bcast(&base_seed, 1, MPI_UNSIGNED, 0, MPI_COMM_WORLD);

    long double start_time = gettime();

    double local_sum = 0.0;

    #pragma omp parallel reduction(+:local_sum)
    {
        int tid = omp_get_thread_num();
        int num_threads = omp_get_num_threads();

        unsigned int seed = base_seed + myrank * num_threads + tid;

        #pragma omp for
        for (long long i = 0; i < local_N; i++) {
            double u = a + ((double)rand_r(&seed) / RAND_MAX) * (b - a);
            double v = a + ((double)rand_r(&seed) / RAND_MAX) * (b - a);

            local_sum += gauss2d_transformed(u, v);
        }
    }

    double global_sum = 0.0;
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    long double end_time = gettime();
    long double hybrid_time = end_time - start_time;

    if (myrank == 0) {
        long double result = area * (global_sum / N_samples);
        printf("Minták száma: %lld\n", N_samples);
        printf("Eredmény: %.37Lf\n", result);
        printf("Hiba: %.37Lf\n", fabsl(M_PIl - result));
        printf("Idő: %.9Lf mp\n", hybrid_time);
    }

    MPI_Finalize();
    return 0;
}