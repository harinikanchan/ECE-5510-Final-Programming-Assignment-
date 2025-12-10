#!/bin/bash

# Create results directory if it doesn't exist
mkdir -p results

# Output file
OUTPUT="results/data.csv"

# Write CSV header
echo "implementation,threads,operations,time_sec,throughput_ops_sec,latency_us" > $OUTPUT

# Number of operations per thread
OPS=1000000

echo "Starting benchmarks..."
echo "Operations per thread: $OPS"
echo ""

# Test different push/pop ratios (optional - comment out if you want just 50/50)
PUSH_RATIOS=(0.5)  # Add 0.8 0.2 for more experiments

for RATIO in "${PUSH_RATIOS[@]}"; do
    echo "Testing with push ratio: $RATIO"
    
    # Sequential baseline (single thread)
    echo "  Running sequential..."
    ./benchmark seq 1 $OPS $RATIO >> $OUTPUT
    
    # Test different thread counts
    for THREADS in 1 2 4 8 16 32; do
        echo "  Running lock-based with $THREADS threads..."
        ./benchmark lock $THREADS $OPS $RATIO >> $OUTPUT
        
        echo "  Running lock-free with $THREADS threads..."
        ./benchmark lockfree $THREADS $OPS $RATIO >> $OUTPUT
    done
done

echo ""
echo "Benchmarks complete!"
echo "Results saved to: $OUTPUT"
echo ""
echo "Summary:"
wc -l $OUTPUT
echo ""
echo "First few lines:"
head -n 10 $OUTPUT
