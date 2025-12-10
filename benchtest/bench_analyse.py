#!/usr/bin/env python3
"""
Analyze and visualize lock-free stack benchmark results
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import sys

def load_data(filename='results/data.csv'):
    """Load benchmark results from CSV"""
    try:
        df = pd.read_csv(filename)
        print(f"Loaded {len(df)} benchmark results")
        return df
    except FileNotFoundError:
        print(f"Error: {filename} not found. Run benchmarks first.")
        sys.exit(1)

def plot_throughput_vs_threads(df, output='results/throughput_vs_threads.png'):
    """Plot throughput vs number of threads"""
    plt.figure(figsize=(10, 6))
    
    for impl in df['implementation'].unique():
        data = df[df['implementation'] == impl]
        plt.plot(data['threads'], data['throughput_ops_sec'] / 1e6, 
                marker='o', linewidth=2, label=impl)
    
    plt.xlabel('Number of Threads', fontsize=12)
    plt.ylabel('Throughput (Million ops/sec)', fontsize=12)
    plt.title('Stack Implementation Performance Comparison', fontsize=14, fontweight='bold')
    plt.legend(fontsize=11)
    plt.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig(output, dpi=300)
    print(f"Saved: {output}")
    plt.close()

def plot_speedup(df, output='results/speedup.png'):
    """Plot speedup relative to sequential baseline"""
    plt.figure(figsize=(10, 6))
    
    # Get sequential baseline
    seq_throughput = df[df['implementation'] == 'seq']['throughput_ops_sec'].iloc[0]
    
    for impl in ['lock', 'lockfree']:
        data = df[df['implementation'] == impl]
        speedup = data['throughput_ops_sec'] / seq_throughput
        plt.plot(data['threads'], speedup, marker='o', linewidth=2, label=impl)
    
    max_threads = df['threads'].max()
    plt.plot([1, max_threads], [1, max_threads], 'k--', alpha=0.5, label='ideal')
    
    plt.xlabel('Number of Threads', fontsize=12)
    plt.ylabel('Speedup vs Sequential', fontsize=12)
    plt.title('Scalability: Speedup Relative to Sequential Baseline', fontsize=14, fontweight='bold')
    plt.legend(fontsize=11)
    plt.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig(output, dpi=300)
    print(f"Saved: {output}")
    plt.close()

def plot_latency(df, output='results/latency.png'):
    """Plot latency per operation"""
    plt.figure(figsize=(10, 6))
    
    for impl in df['implementation'].unique():
        data = df[df['implementation'] == impl]
        plt.plot(data['threads'], data['latency_us'], 
                marker='o', linewidth=2, label=impl)
    
    plt.xlabel('Number of Threads', fontsize=12)
    plt.ylabel('Latency per Operation (μs)', fontsize=12)
    plt.title('Operation Latency Comparison', fontsize=14, fontweight='bold')
    plt.legend(fontsize=11)
    plt.grid(True, alpha=0.3)
    plt.yscale('log')
    plt.tight_layout()
    plt.savefig(output, dpi=300)
    print(f"Saved: {output}")
    plt.close()

def print_summary_stats(df):
    """Print summary statistics"""
    print("\n" + "="*60)
    print("SUMMARY STATISTICS")
    print("="*60)
    
    for impl in df['implementation'].unique():
        data = df[df['implementation'] == impl]
        print(f"\n{impl.upper()}:")
        print(f"  Max throughput: {data['throughput_ops_sec'].max()/1e6:.2f} M ops/sec")
        print(f"  at {data.loc[data['throughput_ops_sec'].idxmax(), 'threads']} threads")
        print(f"  Min latency: {data['latency_us'].min():.3f} μs")
    
    # Compare lock vs lockfree at max threads
    max_threads = df['threads'].max()
    lock_perf = df[(df['implementation'] == 'lock') & (df['threads'] == max_threads)]['throughput_ops_sec'].iloc[0]
    lockfree_perf = df[(df['implementation'] == 'lockfree') & (df['threads'] == max_threads)]['throughput_ops_sec'].iloc[0]
    
    improvement = (lockfree_perf - lock_perf) / lock_perf * 100
    print(f"\n{'='*60}")
    print(f"Lock-free vs Lock-based at {max_threads} threads:")
    print(f"  Improvement: {improvement:.1f}%")
    print(f"  Lock-free: {lockfree_perf/1e6:.2f} M ops/sec")
    print(f"  Lock-based: {lock_perf/1e6:.2f} M ops/sec")
    print("="*60 + "\n")

def create_latex_table(df, output='results/table.tex'):
    """Generate LaTeX table for report"""
    with open(output, 'w') as f:
        f.write("\\begin{table}[h]\n")
        f.write("\\centering\n")
        f.write("\\caption{Performance Comparison of Stack Implementations}\n")
        f.write("\\begin{tabular}{|l|r|r|r|}\n")
        f.write("\\hline\n")
        f.write("Implementation & Threads & Throughput (M ops/s) & Latency (μs) \\\\\n")
        f.write("\\hline\n")
        
        for impl in ['seq', 'lock', 'lockfree']:
            data = df[df['implementation'] == impl]
            for _, row in data.iterrows():
                f.write(f"{impl} & {row['threads']} & {row['throughput_ops_sec']/1e6:.2f} & {row['latency_us']:.3f} \\\\\n")
        
        f.write("\\hline\n")
        f.write("\\end{tabular}\n")
        f.write("\\end{table}\n")
    
    print(f"Saved: {output}")

def main():
    # Load data
    df = load_data()
    
    # Create results directory if needed
    import os
    os.makedirs('results', exist_ok=True)
    
    # Generate all plots
    plot_throughput_vs_threads(df)
    plot_speedup(df)
    plot_latency(df)
    
    # Generate table for report
    create_latex_table(df)
    
    # Print summary
    print_summary_stats(df)
    
    print("\nAll analysis complete!")
    print("Figures saved in results/ directory")

if __name__ == '__main__':
    main()
