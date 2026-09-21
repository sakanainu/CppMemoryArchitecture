#include <iostream>
#include "LinearAllocator.h"
#include "BenchmarkSoA.h"
#include "BenchmarkAllocator.h" // ← 追加

int main() {
    std::cout << "#############################################\n";
    std::cout << " 統合アーキテクチャ 最終パフォーマンス計測\n";
    std::cout << "#############################################\n\n";

    std::cout << "=== 1. アロケータ ベンチマーク ===\n";
    BenchmarkAllocator::RunBenchmark();

    std::cout << "\n=== 2. データ指向設計(SoA) ベンチマーク ===\n";
    BenchmarkSoA::RunBenchmark();

    std::cout << "\n全計測を終了します。\n";
    return 0;
}