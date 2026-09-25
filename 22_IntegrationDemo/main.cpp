#include <iostream>
#include "LinearAllocator.h"
#include "BenchmarkSoA.h"

void DemoAllocator() {
    std::cout << "\n--- 1. Custom Allocator Demonstration ---\n";

    // システム起動時に一括でメモリを確保し、OSの動的割り当てを回避
    LinearAllocator enginePool(10000);
    std::cout << "  [System] Allocated memory pool (Capacity: " << enginePool.getCapacity() << ")\n";

    // プールから直接アドレスを切り出す（OS側の検索コストなしのO(1)割り当て）
    float* playerCoords = enginePool.allocate(3);
    playerCoords[0] = 10.0f;
    playerCoords[1] = 20.5f;
    playerCoords[2] = 30.0f;

    std::cout << "  [Memory] Allocated 3 elements instantly without OS overhead.\n";
    std::cout << "  [Status] Pool usage: " << enginePool.getUsed() << " / " << enginePool.getCapacity() << "\n";
}

void DemoBenchmark() {
    std::cout << "\n--- 2. Data-Oriented Design (SoA) Benchmark ---\n";
    // これまでに検証したSoA vs AoSの精密ベンチマークモジュールを呼び出す
    BenchmarkSoA::RunBenchmark();
}

int main() {
    std::cout << "#############################################\n";
    std::cout << " [Integrated Architecture Validation System]\n";
    std::cout << "#############################################\n";

    DemoAllocator();
    DemoBenchmark();

    std::cout << "\n[System] All demonstrations completed successfully.\n";
    return 0;
}