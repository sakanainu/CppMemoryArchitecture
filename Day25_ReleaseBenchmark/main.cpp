#include <iostream>
#include "LinearAllocator.h"
#include "BenchmarkSoA.h"
#include "BenchmarkAllocator.h" 

int main() {
    std::cout << "#############################################\n";
    std::cout << " [Integrated Architecture : Final Release Benchmark]\n";
    std::cout << "#############################################\n\n";

    std::cout << "--- 1. Allocator Performance Benchmark ---\n";
    // OS標準アロケータとカスタムアロケータの速度比較
    BenchmarkAllocator::RunBenchmark();

    std::cout << "\n--- 2. Data-Oriented Design (SoA) Benchmark ---\n";
    // オブジェクト指向配置(AoS)とデータ指向配置(SoA)の速度比較
    BenchmarkSoA::RunBenchmark();

    std::cout << "\n[System] All benchmarks completed successfully.\n";
    return 0;
}