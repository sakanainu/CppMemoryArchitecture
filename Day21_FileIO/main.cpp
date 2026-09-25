#include <iostream>
#include <fstream>
#include <chrono>

// --- シンプルな固定長アロケータ (Linear Allocator) ---
// 起動時に一括でメモリを確保し、動的な再確保(リアロケーション)を発生させない
class LinearAllocator {
public:
    float* memory_block;
    size_t capacity;
    size_t current_size;

    LinearAllocator(size_t max_elements) {
        // OSへの割り当て要求は起動時の1回のみに限定する
        memory_block = new float[max_elements];
        capacity = max_elements;
        current_size = 0;

        std::cout << "  [System] Pre-allocated " << max_elements * sizeof(float)
            << " bytes for memory pool.\n\n";
    }

    ~LinearAllocator() {
        delete[] memory_block;
    }
};

int main() {
    std::cout << "[Resource Manager : Linear Allocator Direct Load]\n\n";

    // 1. メモリプールの準備：最大1万体分のバッファを事前確保
    LinearAllocator enemyXPool(10000);

    // 2. ストレージからのファイル読み込み設定
    std::ifstream file("enemies.txt");
    if (!file) {
        std::cerr << "  [Error] enemies.txt not found.\n";
        return 1;
    }

    std::cout << "  Loading resources from file...\n";
    auto start = std::chrono::high_resolution_clock::now();

    // 3. ファイルからメモリプールの番地へ直接データを書き込む
    float temp_val;
    while (file >> temp_val && enemyXPool.current_size < enemyXPool.capacity) {
        // std::vector等で発生する「キャパシティ超過時の再確保とコピー」を物理的に排除し、
        // 事前確保した番地へ直接データを流し込む。
        enemyXPool.memory_block[enemyXPool.current_size] = temp_val;
        enemyXPool.current_size++;
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "--- Load Complete ---\n";
    std::cout << "  Execution time : " << duration << " us\n";
    std::cout << "  Loaded elements: " << enemyXPool.current_size << " items directly into pool.\n\n";

    // ロード結果の確認
    std::cout << "[Verification]\n";
    for (size_t i = 0; i < enemyXPool.current_size; ++i) {
        std::cout << "  Enemy[" << i << "] X-coord: " << enemyXPool.memory_block[i] << "\n";
    }

    return 0;
}