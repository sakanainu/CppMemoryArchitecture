#include <iostream>
#include <vector>
#include <chrono>
#include <utility>

int main() {
    std::cout << "[Performance Evaluation : Copy vs Move Semantics]\n\n";

    // 1. 100万個の要素を持つ巨大な配列(ベクター)をヒープ上に確保
    const int DATA_SIZE = 1000000;
    std::vector<int> original_data(DATA_SIZE, 777);

    std::cout << "  [Init] original_data heap address : " << original_data.data() << "\n\n";

    // ==========================================
    // 【検証1】 従来の「コピー代入」によるデータ複製（ディープコピー）
    // ==========================================
    std::vector<int> copy_target;

    auto start_copy = std::chrono::high_resolution_clock::now();
    // コピー代入 (=) : 別の番地を新規確保し、全データを複製する
    copy_target = original_data;
    auto end_copy = std::chrono::high_resolution_clock::now();

    auto duration_copy = std::chrono::duration_cast<std::chrono::microseconds>(end_copy - start_copy).count();

    std::cout << "--- Test 1: Copy Assignment (=) ---\n";
    std::cout << "  Execution time   : " << duration_copy << " us\n";
    std::cout << "  copy_target addr : " << copy_target.data() << " (Deep copy: New memory allocated)\n\n";

    // ==========================================
    // 【検証2】 ムーブセマンティクス（std::move）による所有権の移動
    // ==========================================
    std::vector<int> move_target;

    auto start_move = std::chrono::high_resolution_clock::now();
    // ムーブ代入 (std::move) : データの複製は行わず、ポインタの所有権だけを奪い取る
    move_target = std::move(original_data);
    auto end_move = std::chrono::high_resolution_clock::now();

    auto duration_move = std::chrono::duration_cast<std::chrono::microseconds>(end_move - start_move).count();

    std::cout << "--- Test 2: Move Assignment (std::move) ---\n";
    std::cout << "  Execution time   : " << duration_move << " us\n";
    std::cout << "  move_target addr : " << move_target.data() << " (Ownership transferred: Same address)\n";

    // ムーブ後の original_data の状態（抜け殻）を確認
    std::cout << "  original_data addr after move: " << original_data.data() << " (Hollowed out / Null)\n";

    return 0;
}
