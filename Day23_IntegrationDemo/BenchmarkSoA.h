#pragma once
#include <iostream>
#include <vector>
#include <chrono>

// =====================================================================
// [モジュール] AoS vs SoA キャッシュライン利用効率ベンチマーク
// 目的: データ指向設計によるメモリ帯域の最適化をミリ秒単位で実証する
// =====================================================================

struct GameObjectAoS {
    float x, y, z;
    int hp, mp;
    char name[32];
    bool isActive;
    float dummyData[4];
};

struct EnemySystemSoA {
    std::vector<float> x;
    std::vector<float> y;
    std::vector<float> z;
    std::vector<int> hp;
};

class BenchmarkSoA {
public:
    static void RunBenchmark() {
        constexpr int DATA_SIZE = 10000000;
        constexpr int ITERATIONS = 50;

        std::cout << "[ベンチマーク] データ数: " << DATA_SIZE << ", 試行回数: " << ITERATIONS << "回\n";

        std::vector<GameObjectAoS> aos_objects(DATA_SIZE);
        for (int i = 0; i < DATA_SIZE; ++i) aos_objects[i].x = 0.0f;

        EnemySystemSoA soa_objects;
        soa_objects.x.resize(DATA_SIZE, 0.0f);

        // --- AoS 計測 ---
        long long aos_total_micro = 0;
        for (int iter = 0; iter < ITERATIONS; ++iter) {
            auto start = std::chrono::high_resolution_clock::now();
            for (int i = 0; i < DATA_SIZE; ++i) aos_objects[i].x += 1.0f;
            auto end = std::chrono::high_resolution_clock::now();
            aos_total_micro += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        }

        // --- SoA 計測 ---
        long long soa_total_micro = 0;
        for (int iter = 0; iter < ITERATIONS; ++iter) {
            auto start = std::chrono::high_resolution_clock::now();
            for (int i = 0; i < DATA_SIZE; ++i) soa_objects.x[i] += 1.0f;
            auto end = std::chrono::high_resolution_clock::now();
            soa_total_micro += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        }

        double aos_avg = (aos_total_micro / ITERATIONS) / 1000.0;
        double soa_avg = (soa_total_micro / ITERATIONS) / 1000.0;
        double speedup = aos_avg / soa_avg;

        std::cout << "  -> [AoS] 平均処理時間: " << aos_avg << " ms\n";
        std::cout << "  -> [SoA] 平均処理時間: " << soa_avg << " ms\n";
        std::cout << "  => L3キャッシュラインの最適化により 約 " << speedup << " 倍の高速化\n";
    }
};