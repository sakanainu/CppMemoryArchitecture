#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <random>
#include <chrono>

int main() {
    std::cout << "[Performance Evaluation : CPU Cache Line & Memory Access]\n\n";

    const int DATA_SIZE = 1000000;

    // 100万個のデータ配列
    std::vector<int> data(DATA_SIZE, 1);

    // 連続アクセス用のインデックス配列 (0, 1, 2, 3...)
    std::vector<int> indices(DATA_SIZE);
    std::iota(indices.begin(), indices.end(), 0);

    // ランダムアクセス用にインデックスをシャッフル
    std::vector<int> random_indices = indices;
    std::mt19937 rng(42);
    std::shuffle(random_indices.begin(), random_indices.end(), rng);

    long long sum_sequential = 0;
    long long sum_random = 0;

    // ==========================================
    // 【検証1】 連続アクセス (Sequential Access)
    // ==========================================
    auto start_seq = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < DATA_SIZE; ++i) {
        sum_sequential += data[indices[i]];
    }
    auto end_seq = std::chrono::high_resolution_clock::now();
    auto duration_seq = std::chrono::duration_cast<std::chrono::microseconds>(end_seq - start_seq).count();

    std::cout << "--- Test 1: Sequential Access ---\n";
    std::cout << "  Execution time : " << duration_seq << " us\n\n";

    // ==========================================
    // 【検証2】 ランダムアクセス (Random Access)
    // ==========================================
    auto start_rnd = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < DATA_SIZE; ++i) {
        sum_random += data[random_indices[i]];
    }
    auto end_rnd = std::chrono::high_resolution_clock::now();
    auto duration_rnd = std::chrono::duration_cast<std::chrono::microseconds>(end_rnd - start_rnd).count();

    std::cout << "--- Test 2: Random Access ---\n";
    std::cout << "  Execution time : " << duration_rnd << " us\n\n";

    // コンパイラ最適化によるループ削除を防ぐためのダミー出力
    std::cout << "  (Optimizer bypass - Result sum: " << sum_sequential + sum_random << ")\n";

    return 0;
}