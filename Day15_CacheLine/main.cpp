#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <random>
#include <chrono>
int main() {
    std::cout << "--- Day 15: 連続アクセス vs ランダムアクセス 速度比較 ---\n\n";
    const int DATA_SIZE = 1000000;
    // 100万個の「1」が入ったデータ配列
    std::vector<int> data(DATA_SIZE, 1);
    // アクセス順序を決めるインデックス配列 (0, 1, 2, 3...)
    std::vector<int> indices(DATA_SIZE);
    std::iota(indices.begin(), indices.end(), 0);
    // ランダムアクセス用にインデックスをシャッフルした配列を準備
    std::vector<int> random_indices = indices;
    std::mt19937 rng(42);
    std::shuffle(random_indices.begin(), random_indices.end(), rng);
    long long sum_sequential = 0;
    long long sum_random = 0;
    // ==========================================
        // 実験1: 連続アクセス (0, 1, 2, 3...)
        // ==========================================
    auto start_seq = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < DATA_SIZE; ++i) {
        sum_sequential += data[indices[i]];
    }
    auto end_seq = std::chrono::high_resolution_clock::now();
    auto duration_seq = std::chrono::duration_cast<std::chrono::microseconds>(end_seq - start_seq).count();
    std::cout << "【連続アクセス (Sequential)】\n";
    std::cout << "処理時間: " << duration_seq << " マイクロ秒\n\n";
    // ==========================================
        // 実験2: ランダムアクセス (バラバラのインデックス)
        // ==========================================
    auto start_rnd = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < DATA_SIZE; ++i) {
        sum_random += data[random_indices[i]];
    }
    auto end_rnd = std::chrono::high_resolution_clock::now();
    auto duration_rnd = std::chrono::duration_cast<std::chrono::microseconds>(end_rnd - start_rnd).count();
    std::cout << "【ランダムアクセス (Random)】\n";
    std::cout << "処理時間: " << duration_rnd << " マイクロ秒\n\n";
    // コンパイラの最適化によってループごと消されるのを防ぐためのダミー出力
    std::cout << "(Dummy Output: " << sum_sequential + sum_random << ")\n";
    return 0;
}
