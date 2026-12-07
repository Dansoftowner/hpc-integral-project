#!/bin/bash

RESULTS_FILE="gauss2d_montecarlo_seq_results.csv"
RUNS=5

echo "N,Hiba,Idő" > "$RESULTS_FILE"

for ((N=1; N<=1000000000; N*=10))
do
    for ((r=1; r<=RUNS; r++))
    do
        OUTPUT=$(./gauss2d_montecarlo_integral_seq "$N")
        
        HIBA=$(echo "$OUTPUT" | awk '/Hiba/ {print $2}')
        IDO=$(echo "$OUTPUT" | awk '/Idő/ {print $2}')
        
        echo "$N,$HIBA,$IDO" >> "$RESULTS_FILE"
    done
done