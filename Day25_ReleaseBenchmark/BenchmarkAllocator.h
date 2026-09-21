#pragma once
#include <iostream>
#include <chrono>
#include "LinearAllocator.h"

// =====================================================================
// [モジュール] メモリアロケータ ベンチマーク
// 目的: OS標準のnew/deleteと、自作プールアロケータの速度差を計測する
// =====================================================================
class BenchmarkAllocator {
public:
    static void RunBenchmark() {
        constexpr int ALLOC_COUNT = 1000000;
        std::cout << "[ベンチマーク] メモリ確保・破棄: " << ALLOC_COUNT << "回\n";

        // コンパイラの過剰な最適化（ループの消去）を防ぐためのダミー変数
        volatile float dummy_val = 0;

        // --- 1. 標準OSアロケータ (new / delete) ---
        auto start_os = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < ALLOC_COUNT; ++i) {
            float* ptr = new float;
            *ptr = 1.0f;
            dummy_val = *ptr;
            delete ptr;
        }
        auto end_os = std::chrono::high_resolution_clock::now();
        long long os_micro = std::chrono::duration_cast<std::chrono::microseconds>(end_os - start_os).count();

        // --- 2. カスタムアロケータ (プールからの切り出し) ---
        LinearAllocator pool(ALLOC_COUNT);
        auto start_pool = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < ALLOC_COUNT; ++i) {
            float* ptr = pool.allocate(1);
            *ptr = 1.0f;
            dummy_val = *ptr;
        }
        pool.reset(); // 100万回分の破棄をポインタの巻き戻し1回で済ませる
        auto end_pool = std::chrono::high_resolution_clock::now();
        long long pool_micro = std::chrono::duration_cast<std::chrono::microseconds>(end_pool - start_pool).count();

        std::cout << "  -> [標準 new/delete] 処理時間: " << os_micro / 1000.0 << " ms\n";
        std::cout << "  -> [カスタムアロケータ] 処理時間: " << pool_micro / 1000.0 << " ms\n";

        double speedup = (double)os_micro / (pool_micro == 0 ? 1 : pool_micro); // 0割防止
        std::cout << "  => OSコールをバイパスすることで 約 " << speedup << " 倍の高速化\n";
    }
};