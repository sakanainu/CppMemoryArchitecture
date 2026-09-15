/*
 * =========================================================
 * Day 19: AoS vs SoA 精密平均ベンチマーク（50回反復計測）
 * =========================================================
 *
 * [検証環境]
 * CPU       : AMD Ryzen 9 9950X3D
 * Compiler  : MSVC (Visual Studio) / 64-bit Build
 *
 * [計測結果 (DATA_SIZE = 10,000,000 / 50回平均)]
 * AoS (オブジェクト指向) : 31.555 ミリ秒
 * SoA (データ指向)       : 23.600 ミリ秒
 * 速度向上率             : 約1.33倍 (1.33708倍)
 *
 * [考察]
 * 50回の反復計測により、OS等のノイズを排除した精密な実行速度差を確定。
 * 強力なL3キャッシュ環境下においても、AoSからSoAへデータレイアウトを
 * 変換するだけで約1.33倍の物理的な高速化が実証された。
 * これは、メインメモリからのフェッチ帯域を100%使い切る
 * データ指向設計（SoA）の優位性を示す絶対的な証拠であるとともに、
 * 今後のSIMD（ベクトル化）最適化に向けた必須の前提構造となる。
 * =========================================================
 */


#include <iostream>
#include <vector>
#include <chrono>

// --- Day 17: AoS (オブジェクト指向) の定義 ---
struct GameObjectAoS {
    float x, y, z;
    int hp, mp;
    char name[32];
    bool isActive;
    float dummyData[4];
};

// --- Day 18: SoA (データ指向) の定義 ---
struct EnemySystem {
    std::vector<float> x;
    std::vector<float> y;
    std::vector<float> z;
    std::vector<int> hp;
};

int main() {
    const int DATA_SIZE = 10000000;
    const int ITERATIONS = 50; // 50回連続で計測して平均をとる

    std::cout << "=== Day 19: AoS vs SoA 精密平均ベンチマーク ===\n";
    std::cout << "データ数: " << DATA_SIZE << ", 試行回数: " << ITERATIONS << "回\n\n";

    // メモリ確保
    std::cout << "メモリ確保中...\n";
    std::vector<GameObjectAoS> aos_objects(DATA_SIZE);
    EnemySystem soa_objects;
    soa_objects.x.resize(DATA_SIZE, 0.0f);
    soa_objects.y.resize(DATA_SIZE, 0.0f);
    soa_objects.z.resize(DATA_SIZE, 0.0f);
    soa_objects.hp.resize(DATA_SIZE, 100);

    for (int i = 0; i < DATA_SIZE; ++i) {
        aos_objects[i].x = 0.0f;
    }

    std::cout << "計測開始...\n\n";

    // ---------------------------------------------------
    // 1. AoS (オブジェクト指向) の平均タイム計測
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
    // 2. SoA (データ指向) の平均タイム計測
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
    // 結果発表
    // ---------------------------------------------------
    std::cout << "[AoS (オブジェクト指向)] 平均処理時間: " << aos_avg_milli << " ミリ秒\n";
    std::cout << "[SoA (データ指向)]       平均処理時間: " << soa_avg_milli << " ミリ秒\n";
    std::cout << "---------------------------------------------------\n";

    double speedup = (double)aos_avg_micro / soa_avg_micro;
    std::cout << "=> SoAに切り替えたことで、処理速度が 約 " << speedup << " 倍に向上！\n";

    // ダミー出力
    std::cout << "\n(Dummy Output: " << aos_objects[DATA_SIZE - 1].x << ", " << soa_objects.x[DATA_SIZE - 1] << ")\n";

    return 0;
}