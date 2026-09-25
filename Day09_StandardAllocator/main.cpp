#include <iostream>
#include <chrono>

int main() {
    std::cout << "[Performance Evaluation : Standard Allocator (OS new/delete)]\n";

    // 計測回数: 100万回
    constexpr int ITERATION_COUNT = 1000000;
    std::cout << "  Executing " << ITERATION_COUNT << " allocations/deallocations...\n";

    // 計測スタート
    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < ITERATION_COUNT; ++i) {
        int* ptr = new int(i);
        delete ptr;
    }

    // 計測ストップ
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "  Execution time : " << duration.count() << " ms\n";

    return 0;
}