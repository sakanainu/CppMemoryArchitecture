#include <iostream>
#include <vector>
#include <chrono>
#include <string>

// AoS (Array of Structures) : 典型的なオブジェクト指向のデータ配置
struct GameObjectAoS {
    float x, y, z;      // 今回の計算で使用するデータ

    // 以下、今回のX座標の更新には不要だが、メモリ上に混在するデータ群
    int hp;
    int mp;
    char name[32];      // キャッシュラインを圧迫するためのダミー
    bool isActive;
    float dummyData[4];
};

int main() {
    std::cout << "[Performance Evaluation : AoS Memory Layout]\n\n";

    // 巨大なL3キャッシュを突破してメインメモリへのフェッチを強制するため、1000万個の配列を確保
    const int DATA_SIZE = 10000000;

    std::cout << "  Allocating memory...\n";
    std::vector<GameObjectAoS> objects(DATA_SIZE);

    for (int i = 0; i < DATA_SIZE; ++i) {
        objects[i].x = 0.0f;
    }

    std::cout << "  Executing benchmark...\n";
    auto start = std::chrono::high_resolution_clock::now();

    // X座標だけを更新する
    // ※CPUはX座標(4Byte)だけが欲しいが、ハードウェアの仕様上、周辺の不要なデータも64Byteの塊としてキャッシュに引き込まれる
    for (int i = 0; i < DATA_SIZE; ++i) {
        objects[i].x += 1.0f;
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "--- Test : AoS (Array of Structures) ---\n";
    std::cout << "  Execution time : " << duration << " us\n\n";

    // コンパイラ最適化によるループ削除を防ぐダミー出力
    std::cout << "  (Optimizer bypass - Result: " << objects[DATA_SIZE - 1].x << ")\n";

    return 0;
}