#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#include "../include/stack.h"

#define DEFAULT_OPS 1000000

typedef enum {
    SEQUENTIAL,
    LOCK_BASED,
    LOCK_FREE
} stack_type_t;

// Benchmark configuration
typedef struct {
    stack_type_t type;
    int num_threads;
    int ops_per_thread;
    double push_ratio;  
} bench_config_t;

// Run sequential benchmark
double bench_sequential(int total_ops) {
    stack_seq_t* stack = stack_seq_create();
    double start = omp_get_wtime();
    
    // Push phase
    for (int i = 0; i < total_ops; i++) {
        stack_seq_push(stack, i);
    }
    
    // Pop phase
    int value;
    for (int i = 0; i < total_ops; i++) {
        stack_seq_pop(stack, &value);
    }
    
    double end = omp_get_wtime();
    stack_seq_destroy(stack);
    
    return end - start;
}

// Run lock-based benchmark
double bench_lock(int num_threads, int ops_per_thread, double push_ratio) {
    stack_lock_t* stack = stack_lock_create();
    
    // Pre-populate stack to avoid empty pops
    for (int i = 0; i < ops_per_thread * num_threads / 2; i++) {
        stack_lock_push(stack, i);
    }
    
    double start = omp_get_wtime();
    
    #pragma omp parallel num_threads(num_threads)
    {
        int tid = omp_get_thread_num();
        unsigned int seed = tid + 42;
        
        for (int i = 0; i < ops_per_thread; i++) {
            double r = (double)rand_r(&seed) / RAND_MAX;
            if (r < push_ratio) {
                stack_lock_push(stack, tid * ops_per_thread + i);
            } else {
                int value;
                stack_lock_pop(stack, &value);
            }
        }
    }
    
    double end = omp_get_wtime();
    stack_lock_destroy(stack);
    
    return end - start;
}

// Run lock-free benchmark
double bench_lockfree(int num_threads, int ops_per_thread, double push_ratio) {
    stack_lockfree_t* stack = stack_lockfree_create();
    
    // Pre-populate stack to avoid empty pops
    for (int i = 0; i < ops_per_thread * num_threads / 2; i++) {
        stack_lockfree_push(stack, i);
    }
    
    double start = omp_get_wtime();
    
    #pragma omp parallel num_threads(num_threads)
    {
        int tid = omp_get_thread_num();
        unsigned int seed = tid + 42;
        
        for (int i = 0; i < ops_per_thread; i++) {
            double r = (double)rand_r(&seed) / RAND_MAX;
            if (r < push_ratio) {
                stack_lockfree_push(stack, tid * ops_per_thread + i);
            } else {
                int value;
                stack_lockfree_pop(stack, &value);
            }
        }
    }
    
    double end = omp_get_wtime();
    stack_lockfree_destroy(stack);
    
    return end - start;
}

void print_usage(const char* prog) {
    printf("Usage: %s <type> <threads> <ops> [push_ratio]\n", prog);
    printf("  type: seq, lock, lockfree\n");
    printf("  threads: number of threads (ignored for seq)\n");
    printf("  ops: operations per thread\n");
    printf("  push_ratio: fraction of push ops (default: 0.5)\n");
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        print_usage(argv[0]);
        return 1;
    }
    
    // Parse arguments
    bench_config_t config;
    
    if (strcmp(argv[1], "seq") == 0) {
        config.type = SEQUENTIAL;
    } else if (strcmp(argv[1], "lock") == 0) {
        config.type = LOCK_BASED;
    } else if (strcmp(argv[1], "lockfree") == 0) {
        config.type = LOCK_FREE;
    } else {
        fprintf(stderr, "Unknown type: %s\n", argv[1]);
        return 1;
    }
    
    config.num_threads = atoi(argv[2]);
    config.ops_per_thread = atoi(argv[3]);
    config.push_ratio = (argc > 4) ? atof(argv[4]) : 0.5;
    
    // Run benchmark
    double elapsed;
    int total_ops;
    
    if (config.type == SEQUENTIAL) {
        total_ops = config.ops_per_thread;
        elapsed = bench_sequential(total_ops);
    } else if (config.type == LOCK_BASED) {
        total_ops = config.num_threads * config.ops_per_thread;
        elapsed = bench_lock(config.num_threads, config.ops_per_thread, config.push_ratio);
    } else {
        total_ops = config.num_threads * config.ops_per_thread;
        elapsed = bench_lockfree(config.num_threads, config.ops_per_thread, config.push_ratio);
    }
    
    double throughput = total_ops / elapsed;
    double latency_us = (elapsed * 1e6) / total_ops;
    
    // Print results in CSV format
    printf("%s,%d,%d,%.6f,%.2f,%.3f\n",
           argv[1], config.num_threads, total_ops, 
           elapsed, throughput, latency_us);
    
    return 0;
}
