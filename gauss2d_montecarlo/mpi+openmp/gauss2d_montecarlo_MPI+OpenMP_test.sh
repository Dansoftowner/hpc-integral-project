#!/bin/bash
#SBATCH --job-name=gauss2d_mpi_omp
#SBATCH --output=gauss2d_mpi_omp_%j.out
#SBATCH --error=gauss2d_mpi_omp_%j.err
#SBATCH --ntasks=2
#SBATCH --cpus-per-task=2
#SBATCH --time=00:05:00

export OMP_NUM_THREADS=$SLURM_CPUS_PER_TASK

RESULTS_FILE="gauss2d_montecarlo_MPI_OMP_results.csv"
RUNS=5

echo "N,Hiba,Idő" > "$RESULTS_FILE"

for ((N=1; N<=1000000000; N*=10))
do
    for ((r=1; r<=RUNS; r++))
    do
        OUTPUT=$(srun --cpus-per-task=$SLURM_CPUS_PER_TASK ./gauss2d_montecarlo_integral_MPI+OpenMP "$N")
        
        HIBA=$(echo "$OUTPUT" | awk '/Hiba/ {print $2}')
        IDO=$(echo "$OUTPUT" | awk '/Idő/ {print $2}')
        
        echo "$N,$HIBA,$IDO" >> "$RESULTS_FILE"
    done
done