#!/bin/bash
#SBATCH --job-name=gauss2d_mpi
#SBATCH --output=gauss2d_mpi_%j.out
#SBATCH --error=gauss2d_mpi_%j.err
#SBATCH --ntasks=4
#SBATCH --time=00:05:00

RESULTS_FILE="gauss2d_montecarlo_MPI_results.csv"
RUNS=5

echo "N,Hiba,Idő" > "$RESULTS_FILE"

for ((N=1; N<=1000000000; N*=10))
do
    for ((r=1; r<=RUNS; r++))
    do
        OUTPUT=$(srun ./gauss2d_montecarlo_integral_MPI "$N")
        
        HIBA=$(echo "$OUTPUT" | awk '/Hiba/ {print $2}')
        IDO=$(echo "$OUTPUT" | awk '/Idő/ {print $2}')
        
        echo "$N,$HIBA,$IDO" >> "$RESULTS_FILE"
    done
done