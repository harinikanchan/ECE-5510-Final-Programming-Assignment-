# Lock-Free Stack Implementation Using OpenMP

A comparative study of sequential, lock-based, and lock-free concurrent stack implementations using OpenMP on multi-core systems.

## Team Members
- Harini Valluru KanchanBabu
- Vaishnavi Vishnukumar Khandelwal

## Project Overview

This project implements and evaluates three stack implementations to demonstrate the performance advantages and trade-offs of lock-free concurrent algorithms:

1. **Sequential Stack** (`stack_seq.c`): Single-threaded baseline implementation
2. **Lock-Based Stack** (`stack_lock.c`): Thread-safe implementation using OpenMP locks
3. **Lock-Free Stack** (`stack_lockfree.c`): Non-blocking implementation using Treiber's algorithm

The project uses OpenMP for parallelization and C11 atomic operations for lock-free synchronization, demonstrating fundamental concepts in concurrent programming and performance analysis.

## Project Structure
```
openmp-project/
├── include/
│   └── stack.h              # Stack interface definitions for all implementations
├── src/
│   ├── main.c              # Benchmark harness with OpenMP timing
│   ├── stack_seq.c         # Sequential stack implementation
│   ├── stack_lock.c        # Lock-based stack using omp_lock_t
│   └── stack_lockfree.c    # Lock-free stack using atomic CAS
├── benchtest/
│   ├── bench_run.sh        # Automated benchmark execution script
│   └── bench_analyse.py    # Python script for data analysis and plotting
├── results/
│   └── data.csv            # Benchmark results (generated after running)
├── Makefile                 # Build system with test and run targets
└── README.md
```

## Implementation Highlights

### OpenMP Features Used

**Threading and Synchronization:**
- `omp_lock_t` - Lock type for mutual exclusion
- `omp_init_lock()`, `omp_set_lock()`, `omp_unset_lock()`, `omp_destroy_lock()` - Lock management
- `#pragma omp parallel num_threads(N)` - Parallel region creation with specified thread count
- `omp_get_thread_num()` - Thread identification for load distribution
- `omp_get_wtime()` - High-resolution wall-clock timing for performance measurement

**Compilation:**
- `-fopenmp` flag enables OpenMP support
- Links OpenMP runtime library automatically

### Lock-Free Synchronization Primitives

**C11 Atomic Operations:**
- `_Atomic(node_t*)` - Atomic pointer type qualifier
- `atomic_init()` - Initialize atomic variable
- `atomic_load_explicit()` - Atomic read with memory ordering
- `atomic_compare_exchange_weak_explicit()` - Compare-and-swap (CAS) operation
- Memory ordering: `memory_order_acquire`, `memory_order_release` for proper synchronization

### Algorithm: Treiber's Lock-Free Stack

The lock-free implementation uses Treiber's algorithm (1986), a classic lock-free data structure:

```c
// Push operation
void stack_lockfree_push(stack_lockfree_t* s, int value) {
    node_t* node = malloc(sizeof(node_t));
    node->value = value;
    
    node_t* old_top;
    do {
        old_top = atomic_load_explicit(&s->top, memory_order_acquire);
        node->next = old_top;
    } while (!atomic_compare_exchange_weak_explicit(
        &s->top, &old_top, node,
        memory_order_release, memory_order_acquire));
}
```

**How it works:**
1. Create new node
2. Read current top of stack (atomically)
3. Point new node to current top
4. Attempt CAS to update top pointer
5. If CAS fails (another thread modified top), retry from step 2
6. If CAS succeeds, operation complete

This ensures correctness without locks through atomic hardware instructions.

## Building the Project

### Prerequisites
- GCC 4.9+ with OpenMP support
- GNU Make
- C11 standard support
- Linux environment (tested on VT rlogin cluster)

### Compilation Commands

```bash
# Clean previous builds
make clean

# Compile with optimizations
make

# Quick sanity check (runs 10K operations)
make test

# Run full benchmark suite
make run
```

### Compiler Flags
```makefile
CFLAGS = -Wall -O3 -fopenmp -std=c11
```
- `-Wall`: Enable all warnings
- `-O3`: Maximum optimization (critical for performance)
- `-fopenmp`: Enable OpenMP support
- `-std=c11`: C11 standard for atomic operations

### Build Output
Successful compilation creates the `benchmark` executable in the project root directory.

## Running Benchmarks

### Quick Test (30 seconds)
```bash
make test
```

Output:
```
Running quick test...
././benchmark seq 1 10000
seq,1,10000,0.000544,18398513.10,0.054
././benchmark lock 2 10000
lock,2,20000,0.002678,7468913.43,0.134
././benchmark lockfree 2 10000
lockfree,2,20000,0.001640,12198541.21,0.082
Test completed successfully!
```

### Full Benchmark Suite (5-10 minutes)
```bash
make run
```

This executes `benchtest/bench_run.sh` which:
- Tests thread counts: 1, 2, 4, 8, 16, 32
- Runs 1,000,000 operations per thread
- Uses 50% push / 50% pop workload
- Outputs results to `results/data.csv`

### Manual Benchmark Execution

```bash
# Format: ./benchmark <type> <threads> <operations> [push_ratio]

# Examples:
./benchmark seq 1 1000000           # Sequential baseline
./benchmark lock 8 1000000 0.5      # Lock-based, 8 threads, 50% push
./benchmark lockfree 16 1000000     # Lock-free, 16 threads, default 50% push
```

**Parameters:**
- `type`: `seq`, `lock`, or `lockfree`
- `threads`: Number of OpenMP threads (ignored for seq)
- `operations`: Operations per thread
- `push_ratio`: Fraction of push operations (0.0-1.0, default: 0.5)

### Output Format

CSV format for easy analysis:
```
implementation,threads,operations,time_sec,throughput_ops_sec,latency_us
lockfree,8,8000000,1.752440,4565064.09,0.219
```

**Columns:**
- `implementation`: Stack type (seq/lock/lockfree)
- `threads`: Number of concurrent threads
- `operations`: Total operations executed
- `time_sec`: Total elapsed time in seconds
- `throughput_ops_sec`: Operations per second (total_ops / time)
- `latency_us`: Average latency per operation in microseconds

## Experimental Results

### Actual Benchmark Data (1M ops/thread, 50% push/pop)

```
Implementation | Threads | Throughput (M ops/s) | Latency (μs)
---------------|---------|---------------------|-------------
Sequential     | 1       | 18.43               | 0.054
Lock-based     | 1       | 30.28               | 0.033
Lock-free      | 1       | 27.06               | 0.037
Lock-based     | 2       | 7.08                | 0.141
Lock-free      | 2       | 13.09               | 0.076
Lock-based     | 4       | 4.23                | 0.237
Lock-free      | 4       | 7.98                | 0.125
Lock-based     | 8       | 1.88                | 0.531
Lock-free      | 8       | 4.57                | 0.219
```

### Performance Analysis

#### Single Thread (No Contention)
```
Lock-based:  30.28 M ops/sec  (fastest)
Lock-free:   27.06 M ops/sec  (-10.6%)
Sequential:  18.43 M ops/sec  (baseline)
```

**Observation:** Lock-based is fastest at 1 thread because uncontended locks are highly optimized. Lock-free has overhead from atomic operations even without contention.

#### Multi-Thread Performance (Contention Increases)

**2 Threads:**
- Lock-free: 13.09 M ops/sec
- Lock-based: 7.08 M ops/sec
- **Lock-free advantage: 1.85x faster**

**4 Threads:**
- Lock-free: 7.98 M ops/sec
- Lock-based: 4.23 M ops/sec
- **Lock-free advantage: 1.89x faster**

**8 Threads:**
- Lock-free: 4.57 M ops/sec
- Lock-based: 1.88 M ops/sec
- **Lock-free advantage: 2.43x faster**

### Key Findings

1. **Scalability:** Lock-free implementation scales significantly better with thread count
2. **Lock Contention:** Lock-based suffers severe performance degradation (30.28 → 1.88 M ops/sec = 94% loss from 1→8 threads)
3. **Sweet Spot:** Lock-free shows clear advantages starting at 2+ threads
4. **Trade-off:** Higher overhead at 1 thread, but superior scalability under contention

### Performance Degradation Pattern

```
Lock-based Throughput Trend:
30.28 → 7.08 → 4.23 → 1.88 M ops/sec
(1th)   (2th)   (4th)   (8th)

Lock-free Throughput Trend:
27.06 → 13.09 → 7.98 → 4.57 M ops/sec
(1th)   (2th)    (4th)   (8th)
```

Lock-based shows exponential degradation, while lock-free maintains more consistent performance.

## Implementation Details

### 1. Sequential Stack (`stack_seq.c`)

Simple pointer manipulation with no synchronization overhead:

```c
void stack_seq_push(stack_seq_t* s, int value) {
    node_t* node = malloc(sizeof(node_t));
    node->value = value;
    node->next = s->top;
    s->top = node;
}

bool stack_seq_pop(stack_seq_t* s, int* value) {
    if (s->top == NULL) return false;
    
    node_t* old_top = s->top;
    *value = old_top->value;
    s->top = old_top->next;
    free(old_top);
    return true;
}
```

**Characteristics:**
- No thread safety
- Minimal overhead
- Baseline for performance comparison

### 2. Lock-Based Stack (`stack_lock.c`)

Uses OpenMP locks for mutual exclusion:

```c
typedef struct {
    node_t* top;
    omp_lock_t lock;  // OpenMP lock
} stack_lock_t;

void stack_lock_push(stack_lock_t* s, int value) {
    node_t* node = malloc(sizeof(node_t));
    node->value = value;
    
    omp_set_lock(&s->lock);      // Acquire lock - blocks if held
    node->next = s->top;
    s->top = node;
    omp_unset_lock(&s->lock);    // Release lock
}
```

**Synchronization mechanism:**
- **Coarse-grained locking**: Single lock protects entire stack
- **Blocking**: Threads wait (block) when lock is held by another thread
- **Serialization**: Only one thread can access stack at any time
- **Critical section**: All stack modifications happen under lock protection

**Advantages:**
- Simple to implement and reason about
- Guarantees mutual exclusion
- Works well at low thread counts

**Disadvantages:**
- Severe performance degradation under high contention
- Threads spend time waiting instead of working
- Does not scale with increasing thread count

### 3. Lock-Free Stack (`stack_lockfree.c`)

Uses atomic compare-and-swap (CAS) operations:

```c
typedef struct {
    _Atomic(node_t*) top;  // Atomic pointer
} stack_lockfree_t;

void stack_lockfree_push(stack_lockfree_t* s, int value) {
    node_t* node = malloc(sizeof(node_t));
    node->value = value;
    
    node_t* old_top;
    do {
        // Atomically read current top
        old_top = atomic_load_explicit(&s->top, memory_order_acquire);
        node->next = old_top;
        
        // Atomically update if top hasn't changed
    } while (!atomic_compare_exchange_weak_explicit(
        &s->top, &old_top, node,
        memory_order_release, memory_order_acquire));
}

bool stack_lockfree_pop(stack_lockfree_t* s, int* value) {
    node_t* old_top;
    node_t* new_top;
    
    do {
        old_top = atomic_load_explicit(&s->top, memory_order_acquire);
        if (old_top == NULL) return false;
        
        new_top = old_top->next;
        *value = old_top->value;  // Read value BEFORE CAS
        
    } while (!atomic_compare_exchange_weak_explicit(
        &s->top, &old_top, new_top,
        memory_order_release, memory_order_acquire));
    
    // Note: free() commented out to avoid double-free in concurrent context
    return true;
}
```

**Synchronization mechanism:**
- **CAS (Compare-And-Swap)**: Hardware atomic instruction
  - Compares expected value with actual value
  - If equal, updates to new value atomically
  - If not equal, returns false and updates expected with actual
- **Retry loop**: On CAS failure, thread immediately retries (no blocking)
- **Non-blocking**: No thread waits for another
- **Lock-free progress**: At least one thread always makes progress

**Memory ordering semantics:**
- `memory_order_acquire`: Ensures all subsequent reads see effects of writes before this operation
- `memory_order_release`: Ensures all previous writes are visible to threads that acquire
- Prevents CPU/compiler reordering that could violate correctness

**Advantages:**
- No blocking or waiting
- Scales well with thread count
- Guaranteed system-wide progress
- Better cache behavior (no lock ping-ponging)

**Disadvantages:**
- More complex to implement correctly
- Higher overhead at low thread counts
- Memory reclamation challenges (see below)
- Susceptible to ABA problem

## Synchronization Techniques Comparison

### Lock-Based Synchronization

**Mechanism:** Mutual exclusion through OpenMP locks

```
Thread 1: [Acquiring lock...] → [Has lock] → [Critical Section] → [Release]
Thread 2: [Waiting...      ] → [Waiting...] → [Acquiring lock...]
Thread 3: [Waiting...      ] → [Waiting...] → [Waiting...      ]
```

**Properties:**
- **Safety:** Guaranteed mutual exclusion
- **Liveness:** Potential deadlock if locks acquired incorrectly (not an issue with single lock)
- **Fairness:** Depends on OS scheduler
- **Scalability:** Poor - serializes all operations

### Lock-Free Synchronization

**Mechanism:** Atomic compare-and-swap with retry

```
Thread 1: Try CAS → Success → Done
Thread 2: Try CAS → Retry → Success → Done
Thread 3: Try CAS → Retry → Retry → Success → Done
```

**Properties:**
- **Safety:** CAS ensures atomic updates
- **Liveness:** Guaranteed system-wide progress (lock-free property)
- **Wait-free progress:** Not achieved (individual threads may retry indefinitely)
- **Scalability:** Excellent - multiple threads make progress concurrently

### Why Lock-Free Scales Better

**Lock-based bottleneck:**
```
Time →  |--T1--|      |--T2--|      |--T3--|      |--T4--|
        Only 1 thread active at a time = serialization
```

**Lock-free concurrency:**
```
Time →  |--T1 retry-success--|
        |--T2 success--|
        |--T3 retry-retry-success--|
        |--T4 retry-success--|
        Multiple threads active simultaneously
```

## Challenges and Solutions

### Challenge 1: Memory Reclamation (Critical Issue)

**Problem:** Cannot safely `free()` nodes immediately after pop in lock-free context

**Scenario:**
```
Time 0: Thread 1 reads top → A
Time 1: Thread 2 pops A, frees it
Time 2: Thread 1 accesses A → CRASH (use-after-free)
```

**Our Approach:**
- Removed `free()` call in `stack_lockfree_pop()`
- Accept memory leak during benchmark execution
- All memory reclaimed when program terminates
- Valid for short-running benchmarks

**Production Solutions:**
1. **Hazard Pointers** (Michael 2004)
   - Threads announce pointers they're accessing
   - Node freed only when no hazard pointer references it
   
2. **Epoch-Based Reclamation** (Fraser 2004)
   - Global epoch counter
   - Nodes retired in current epoch
   - Freed when all threads advance past that epoch
   
3. **Reference Counting**
   - Atomic reference counter per node
   - Free when counter reaches zero

**Code snippet showing issue:**
```c
bool stack_lockfree_pop(stack_lockfree_t* s, int* value) {
    // ... CAS loop ...
    
    // UNSAFE: Another thread might still access old_top
    // free(old_top);  // Can cause double-free or use-after-free
    
    return true;
}
```

### Challenge 2: ABA Problem

**Problem:** CAS can be fooled by pointer reuse

**Scenario:**
```
Initial: top → A → B → C

Thread 1: Reads top = A, gets preempted
Thread 2: Pops A (frees it)
Thread 2: Pops B (frees it)
Thread 2: Pushes A back (reuses A's memory)
Thread 1: CAS(top, A, B) succeeds! (thinks nothing changed)
          But B is invalid now!
```

**Impact:** Can cause memory corruption or crashes

**Solutions (not implemented in this project):**
1. **Tagged Pointers (DCAS)**
   - Use 128-bit CAS with pointer + version counter
   - Increment version on each modification
   - ABA becomes ABA' (different version)

2. **Hazard Pointers**
   - Prevents memory reuse of protected nodes
   - Eliminates ABA by construction

3. **Epoch-Based Reclamation**
   - Delays memory reuse sufficiently
   - Reduces ABA probability dramatically

**Why we didn't solve it:**
- Focus on demonstrating core algorithm and performance
- Real solution adds significant complexity
- Acceptable for educational/benchmark purposes
- Important to acknowledge in report as known limitation

### Challenge 3: Memory Ordering

**Problem:** Modern CPUs reorder memory operations for performance

**Example of incorrect reordering:**
```c
// Thread 1 (push)
node->next = old_top;  // Write 1
top = node;            // Write 2

// Thread 2 (pop)
old_top = top;         // Read 1
next = old_top->next;  // Read 2

// CPU might reorder to: Read 2 before Write 1 completes!
```

**Solution:** Explicit memory ordering with atomics

```c
// Acquire semantics: Subsequent operations cannot move before
old_top = atomic_load_explicit(&s->top, memory_order_acquire);

// Release semantics: Previous operations cannot move after
atomic_compare_exchange_weak_explicit(&s->top, &old_top, node,
    memory_order_release, memory_order_acquire);
```

**Memory Ordering Guarantees:**
- `memory_order_acquire`: Establishes synchronizes-with relationship for reads
- `memory_order_release`: Establishes synchronizes-with relationship for writes
- Together: Ensures proper visibility of memory operations across threads

## Benchmark Methodology

### System Configuration
- **Platform:** Virginia Tech rlogin cluster (dogwood node)
- **CPU:** Multi-core x86_64 processor with shared L3 cache
- **Compiler:** GCC with `-O3` optimization
- **OpenMP:** Default runtime settings

### Workload Design

**Pre-population:**
```c
// Pre-fill stack with N/2 elements to avoid empty pops
for (int i = 0; i < ops_per_thread * num_threads / 2; i++) {
    stack_push(stack, i);
}
```

**Operation Mix:**
- 50% push operations
- 50% pop operations
- Random distribution using per-thread seed (`tid + 42`)

**Thread Distribution:**
```c
#pragma omp parallel num_threads(num_threads)
{
    int tid = omp_get_thread_num();
    unsigned int seed = tid + 42;  // Per-thread RNG
    
    for (int i = 0; i < ops_per_thread; i++) {
        double r = (double)rand_r(&seed) / RAND_MAX;
        if (r < 0.5) {
            push(...);
        } else {
            pop(...);
        }
    }
}
```

### Metrics Measured

1. **Throughput (ops/sec):** 
   - Total operations / elapsed time
   - Higher is better
   - Primary metric for scalability

2. **Latency (μs):**
   - Average time per operation
   - Elapsed time × 10⁶ / total operations
   - Lower is better

3. **Speedup:**
   - Throughput / Sequential baseline
   - Measures parallel efficiency

### Timing Methodology
```c
double start = omp_get_wtime();  // High-resolution timer
// ... benchmark workload ...
double end = omp_get_wtime();
double elapsed = end - start;
```

### Experimental Variables
- **Independent variable:** Number of threads (1, 2, 4, 8, 16, 32)
- **Dependent variables:** Throughput, latency
- **Control variables:** Operations per thread (1M), push ratio (0.5)

## Data Analysis

### Running the Analysis Script

```bash
python3 benchtest/bench_analyse.py
```

**Generates:**
- `results/throughput_vs_threads.png` - Main performance graph
- `results/speedup.png` - Scalability analysis
- `results/latency.png` - Latency comparison
- `results/table.tex` - LaTeX table for report
- Console output with summary statistics

### Example Analysis Output

```
============================================================
SUMMARY STATISTICS
============================================================

SEQ:
  Max throughput: 18.43 M ops/sec
  at 1 threads
  Min latency: 0.054 μs

LOCK:
  Max throughput: 30.28 M ops/sec
  at 1 threads
  Min latency: 0.033 μs

LOCKFREE:
  Max throughput: 27.06 M ops/sec
  at 1 threads
  Min latency: 0.037 μs

============================================================
Lock-free vs Lock-based at 8 threads:
  Improvement: 143.1%
  Lock-free: 4.57 M ops/sec
  Lock-based: 1.88 M ops/sec
============================================================
```

### Manual Data Analysis

```bash
# View all results
cat results/data.csv

# Extract specific thread count
grep ",8," results/data.csv

# Compare implementations at 8 threads
grep "lock,8" results/data.csv
grep "lockfree,8" results/data.csv

# Calculate speedup
# speedup = lockfree_throughput / lock_throughput
# Example: 4.57 / 1.88 = 2.43x
```

## Running on rlogin Cluster

### Interactive Session (Recommended for Development)

```bash
# SSH to rlogin
ssh your_pid@rlogin.cs.vt.edu

# Navigate to project
cd path/to/openmp-project

# Load GCC module (if not default)
module load gcc

# Verify OpenMP support
echo $OMP_NUM_THREADS

# Build and test
make clean
make test

# Run full benchmarks
make run

# Check results
cat results/data.csv
head -20 results/data.csv
```

### Batch Job (SLURM)

For longer runs or when interactive nodes are busy:

```bash
# Create job script
cat > run_benchmark.slurm << 'EOF'
#!/bin/bash
#SBATCH --job-name=lockfree_stack
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=32
#SBATCH --time=00:30:00
#SBATCH --partition=normal_q
#SBATCH --account=your_account

# Load modules
module load gcc

# Navigate to project directory
cd $SLURM_SUBMIT_DIR

# Build
make clean
make

# Run benchmarks
make run

# Timestamp results
cp results/data.csv results/data_$(date +%Y%m%d_%H%M%S).csv

echo "Benchmark complete!"
EOF

# Submit job
sbatch run_benchmark.slurm

# Check status
squeue -u $USER

# View output (after completion)
cat slurm-*.out
```

### Environment Variables (Optional Tuning)

```bash
# Control thread placement
export OMP_PROC_BIND=true      # Bind threads to cores
export OMP_PLACES=cores        # Place threads on physical cores

# Verify settings
export OMP_DISPLAY_ENV=true
./benchmark lock 8 1000

# Disable dynamic thread adjustment
export OMP_DYNAMIC=false
```

## Troubleshooting

### Compilation Issues

**Problem:** `unknown type name '_Atomic'`
```bash
# Ensure C11 standard
gcc -std=c11 ...
```

**Problem:** `undefined reference to 'omp_set_lock'`
```bash
# Missing OpenMP flag
gcc -fopenmp ...
```

**Problem:** Header file not found
```bash
# Check include path
gcc -I./include ...
```

### Runtime Issues

**Problem:** Segmentation fault
```bash
# Check stack limits
ulimit -s unlimited

# Run with debugger
gdb ./benchmark
(gdb) run lockfree 8 1000000
(gdb) backtrace
```

**Problem:** Poor performance
```bash
# Verify optimization
make clean
make  # Should use -O3

# Check system load
htop
top

# Ensure exclusive access (on cluster)
# Request dedicated node
```

**Problem:** Inconsistent results
- System load varies - run multiple trials
- Cache warming effects - first run may be slower
- Other users on shared system - use batch job

### Memory Issues

**Problem:** Out of memory
```bash
# Reduce operations
./benchmark lockfree 8 100000  # Instead of 1M

# Check memory usage
free -h
ps aux | grep benchmark
```

**Note:** Lock-free version will leak memory (intentional). For very long runs or high thread counts, this could exhaust memory.

## Future Work

### Immediate Improvements
1. **Implement hazard pointers** for safe memory reclamation
2. **Solve ABA problem** using tagged pointers or double-width CAS
3. **Add correctness testing** with randomized stress tests
4. **Implement memory bounds** to prevent unbounded leak

### Performance Enhancements
1. **Elimination array** to reduce contention at stack top
2. **Backoff strategies** for failed CAS attempts
3. **NUMA-aware allocation** for multi-socket systems
4. **Cache-line padding** to reduce false sharing

### Extended Experiments
1. **Vary workload ratios** (80/20, 90/10 push/pop)
2. **Different data sizes** (larger node structures)
3. **Hybrid approaches** (lock-free with occasional locking)
4. **Compare with standard libraries** (TBB, libcds)

### Other Data Structures
1. Lock-free queue (Michael-Scott queue)
2. Lock-free deque (work-stealing)
3. Lock-free hash table
4. Lock-free skip list

## References

### Foundational Papers
1. **Treiber, R.K. (1986).** "Systems Programming: Coping with Parallelism." IBM Technical Report RJ 5118.
   - Original lock-free stack algorithm

2. **Michael, M.M. (2004).** "Hazard Pointers: Safe Memory Reclamation for Lock-Free Objects." IEEE Transactions on Parallel and Distributed Systems, 15(6), 491-504.
   - Solution to memory reclamation problem

3. **Herlihy, M., & Shavit, N. (2008).** "The Art of Multiprocessor Programming." Morgan Kaufmann Publishers.
   - Comprehensive textbook on concurrent algorithms

### Standards and Documentation
4. **OpenMP Architecture Review Board. (2021).** "OpenMP Application Programming Interface Specification, Version 5.1."
   - Official OpenMP API reference

5. **ISO/IEC 9899:2011.** "Programming Languages — C (C11)."
   - C11 standard with atomic operations

### Online Resources
6. Preshing on Programming: Lock-Free Programming
   - https://preshing.com/archives/
   
7. 1024cores: Lock-Free Algorithms
   - http://www.1024cores.net/home/lock-free-algorithms

8. Jeff Preshing: Acquire and Release Semantics
   - https://preshing.com/20120913/acquire-and-release-semantics/

## Conclusion

This project successfully demonstrates:

1. **Performance Trade-offs:** Lock-free algorithms have higher overhead at low concurrency but scale dramatically better under contention (2.43x faster at 8 threads)

2. **Synchronization Complexity:** Lock-based synchronization is simpler to implement but creates serialization bottlenecks; lock-free approaches require careful use of atomic operations and memory ordering

3. **Real-World Challenges:** Memory reclamation and ABA problem are fundamental challenges in lock-free programming, requiring sophisticated solutions for production systems

4. **OpenMP Capabilities:** OpenMP provides both traditional locking primitives and supports lock-free algorithms through its compatibility with C11 atomics

The experimental results validate the theoretical advantages of lock-free algorithms for high-contention scenarios while highlighting the implementation complexity and trade-offs involved.

