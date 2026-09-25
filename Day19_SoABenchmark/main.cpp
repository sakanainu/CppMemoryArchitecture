#include <iostream>
#include <vector>
#include <chrono>

// --- AoS (Array of Structures) : オブジェクト指向レイアウト ---
struct GameObjectAoS {
    float x, y, z;
    int hp, mp;
    char name[32];
    bool isActive;
    float dummyData[4];
};

// --- SoA (Structure of Arrays) : データ指向レイアウト ---
struct EnemySystem {
    std::vector<float> x;
    std::vector<float> y;
    std::vector<float> z;
    std::vector<int> hp;
};

int main() {
    const int DATA_SIZE = 10000000;
    const int ITERATIONS = 50; // OSノイズ排除のための反復回数

    std::cout << "[Precision Benchmark : AoS vs SoA Memory Layout]\n";
    std::cout << "  Data Size  : " << DATA_SIZE << "\n";
    std::cout << "  Iterations : " << ITERATIONS << "\n\n";

    std::cout << "  Allocating memory...\n";

    std::vector<GameObjectAoS> aos_objects(DATA_SIZE);

    EnemySystem soa_objects;
    soa_objects.x.resize(DATA_SIZE, 0.0f);
    soa_objects.y.resize(DATA_SIZE, 0.0f);
    soa_objects.z.resize(DATA_SIZE, 0.0f);
    soa_objects.hp.resize(DATA_SIZE, 100);

    for (int i = 0; i < DATA_SIZE; ++i) {
        aos_objects[i].x = 0.0f;
    }

    std::cout << "  Executing benchmarks...\n\n";

    // ---------------------------------------------------
    // 1. AoS の平均タイム計測
    // ---------------------------------------------------
    long long aos_total_micro = 0;
    for (int iter = 0; iter < ITERATIONS; ++iter) {
        auto start = std::chrono::high_resolution_clock::now();

        for (int i = 0; i < DATA_SIZE; ++i) {
            aos_objects[i].x += 1.0f;
        }

        auto end = std::chrono::high_resolution_clock::now();
        aos_total_micro += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    }
    long long aos_avg_micro = aos_total_micro / ITERATIONS;
    double aos_avg_milli = aos_avg_micro / 1000.0;

    // ---------------------------------------------------
    // 2. SoA の平均タイム計測
    // ---------------------------------------------------
    long long soa_total_micro = 0;
    for (int iter = 0; iter < ITERATIONS; ++iter) {
        auto start = std::chrono::high_resolution_clock::now();

        for (int i = 0; i < DATA_SIZE; ++i) {
            soa_objects.x[i] += 1.0f;
        }

        auto end = std::chrono::high_resolution_clock::now();
        soa_total_micro += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    }
    long long soa_avg_micro = soa_total_micro / ITERATIONS;
    double soa_avg_milli = soa_avg_micro / 1000.0;

    // ---------------------------------------------------
    // 結果出力
    // ---------------------------------------------------
    std::cout << "--- Benchmark Results (" << ITERATIONS << " runs avg) ---\n";
    std::cout << "  AoS (Object-Oriented) : " << aos_avg_milli << " ms\n";
    std::cout << "  SoA (Data-Oriented)   : " << soa_avg_milli << " ms\n";
    std::cout << "  -------------------------------------\n";

    double speedup = (double)aos_avg_micro / soa_avg_micro;
    std::cout << "  => SoA Speedup Factor : x" << speedup << "\n\n";

    // コンパイラ最適化バイパス
    std::cout << "  (Optimizer bypass - AoS: " << aos_objects[DATA_SIZE - 1].x
        << ", SoA: " << soa_objects.x[DATA_SIZE - 1] << ")\n";

    return 0;
}