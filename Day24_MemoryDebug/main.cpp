// メモリリーク検出用のマクロとヘッダ（※インクルード順序が重要）
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

#include <iostream>
#include "LinearAllocator_NG.h" // 意図的に解放処理を外したテスト用アロケータ
#include "BenchmarkSoA.h"

void DemoAllocator() {
    std::cout << "\n--- 1. Custom Allocator Demonstration (NG Version) ---\n";

    LinearAllocator enginePool(10000);
    std::cout << "  [System] Allocated memory pool (Capacity: " << enginePool.getCapacity() << ")\n";

    float* playerCoords = enginePool.allocate(3);
    playerCoords[0] = 10.0f;
    playerCoords[1] = 20.5f;
    playerCoords[2] = 30.0f;

    std::cout << "  [Memory] Allocated 3 elements instantly.\n";
    std::cout << "  [Status] Pool usage: " << enginePool.getUsed() << " / " << enginePool.getCapacity() << "\n";
}

void DemoBenchmark() {
    std::cout << "\n--- 2. Data-Oriented Design (SoA) Benchmark ---\n";
    BenchmarkSoA::RunBenchmark();
}

int main() {
    // プログラム終了時にヒープの未解放領域をスキャンし、Visual Studioの「出力」ウィンドウへダンプする
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::cout << "#############################################\n";
    std::cout << " [Integrated Architecture Validation System]\n";
    std::cout << " [Module: CRT Memory Leak Detection]\n";
    std::cout << "#############################################\n";

    DemoAllocator();
    DemoBenchmark();

    std::cout << "\n[System] All demonstrations completed. Checking for memory leaks...\n";
    return 0;
}