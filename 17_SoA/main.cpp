#include <iostream>
#include <vector>
#include <chrono>

// SoA (Structure of Arrays) : データ指向設計に基づくレイアウト
struct EnemySystem {
    std::vector<float> x;
    std::vector<float> y;
    std::vector<float> z;
    std::vector<int> hp;
};

int main() {
    std::cout << "[Performance Evaluation : SoA Memory Layout]\n\n";

    // 前回のAoSと全く同じ計算量（1000万要素）で比較
    const int DATA_SIZE = 10000000;

    std::cout << "  Allocating memory...\n";
    EnemySystem enemies;

    // 成分ごとに独立した連続配列として確保
    enemies.x.resize(DATA_SIZE, 0.0f);
    enemies.y.resize(DATA_SIZE, 0.0f);
    enemies.z.resize(DATA_SIZE, 0.0f);
    enemies.hp.resize(DATA_SIZE, 100);

    std::cout << "  Executing benchmark...\n";
    auto start = std::chrono::high_resolution_clock::now();

    // X座標のみを更新する
    // 【アーキテクチャ上の利点】
    // 運ばれてくる64バイト(キャッシュライン)の中身は全てX座標(4Byte x 16個)で埋め尽くされている。
    // 不要データのフェッチによる帯域の浪費が一切発生しない。
    for (int i = 0; i < DATA_SIZE; ++i) {
        enemies.x[i] += 1.0f;
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "--- Test : SoA (Structure of Arrays) ---\n";
    std::cout << "  Execution time : " << duration << " us\n\n";

    // コンパイラ最適化によるループ削除を防ぐダミー出力
    std::cout << "  (Optimizer bypass - Result: " << enemies.x[DATA_SIZE - 1] << ")\n";

    return 0;
}