#include <iostream>
#include "LinearAllocator.h"
#include "BenchmarkSoA.h"

/*
 * =========================================================
 * Day 23: 統合アーキテクチャ・デモンストレーション
 *
 * 概要:
 * 本プロジェクトは、ハードウェアの物理的制約（メモリ帯域、キャッシュ）
 * をC++で制御・最適化するための基盤モジュール群である。
 * =========================================================
 */

void DemoAllocator() {
    std::cout << "\n=== 1. カスタムアロケータ デモ ===\n";

    // システム起動時に巨大なメモリを1回だけ確保
    LinearAllocator enginePool(10000);
    std::cout << "容量 " << enginePool.getCapacity() << " のメモリプールを確保しました。\n";

    // OSに頼らず、独自にアドレスを切り出してゲーム側へ渡す
    float* playerCoords = enginePool.allocate(3);
    playerCoords[0] = 10.0f;
    playerCoords[1] = 20.5f;
    playerCoords[2] = 30.0f;

    std::cout << "プールから3要素分のアドレスを即座に割り当てました。\n";
    std::cout << "使用量: " << enginePool.getUsed() << " / " << enginePool.getCapacity() << "\n";
}

void DemoBenchmark() {
    std::cout << "\n=== 2. データ指向設計(SoA) ベンチマーク ===\n";
    BenchmarkSoA::RunBenchmark();
}

int main() {
    std::cout << "#############################################\n";
    std::cout << " 統合アーキテクチャ 検証システム起動\n";
    std::cout << "#############################################\n";

    DemoAllocator();
    DemoBenchmark();

    std::cout << "\n全デモンストレーションを終了します。\n";
    return 0;
}