#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <random>
#include <chrono>

int main() {
    std::cout << "--- Day 15: 連続アクセス vs ランダムアクセス 速度比較 ---\n\n";
    const int DATA_SIZE = 1000000;
    std::vector<int> data(DATA_SIZE, 1);
    std::vector<int> indices(DATA_SIZE);
    std::iota(indices.begin(), indices.end(), 0);
    std::vector<int> random_indices = indices;
    std::mt19937 rng(42);
    std::shuffle(random_indices.begin(), random_indices.end(), rng);

    long long sum = 0;

    // 連続アクセス
    auto start_seq = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < DATA_SIZE; ++i) sum += data[indices[i]];
    auto end_seq = std::chrono::high_resolution_clock::now();
    std::cout << "連続アクセス: " << std::chrono::duration_cast<std::chrono::microseconds>(end_seq - start_seq).count() << " マイクロ秒\n";

    // ランダムアクセス
    auto start_rnd = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < DATA_SIZE; ++i) sum += data[random_indices[i]];
    auto end_rnd = std::chrono::high_resolution_clock::now();
    std::cout << "ランダムアクセス: " << std::chrono::duration_cast<std::chrono::microseconds>(end_rnd - start_rnd).count() << " マイクロ秒\n";

    return 0;
}