#include <iostream>
#include <vector>
#include <chrono>
#include <utility>
int main() {
    std::cout << "--- Day 13: コピー vs ムーブ 速度比較ベンチマーク ---\n\n";
    // 1. 100万個の要素を持つ巨大な配列(ベクター)を作成
    const int DATA_SIZE = 1000000;
    std::vector<int> original_data(DATA_SIZE, 777);
    std::cout << "[初期状態] original_data のデータ領域生アドレス: " << original_data.data() << "\n\n";
    // ==========================================
        // 実験1: 従来の「コピー代入」によるデータ複製
        // ==========================================
    std::vector<int> copy_target;
    // 計測開始
    auto start_copy = std::chrono::high_resolution_clock::now();
    // コピー代入 (=)
    copy_target = original_data;
    // 計測終了
    auto end_copy = std::chrono::high_resolution_clock::now();
    auto duration_copy = std::chrono::duration_cast<std::chrono::microseconds>(end_copy - start_copy).count();
    std::cout << "【コピー代入 (=) の結果】\n";
    std::cout << "処理時間: " << duration_copy << " マイクロ秒\n";
    std::cout << "copy_target のアドレス: " << copy_target.data() << " (完全に別の番地が新規確保された)\n\n";
    // ==========================================
        // 実験2: C++特有の「ムーブ代入」による所有権の移動
        // ==========================================
    std::vector<int> move_target;
    // 計測開始
    auto start_move = std::chrono::high_resolution_clock::now();
    // ムーブ代入 (std::move)
    move_target = std::move(original_data);
    // 計測終了
    auto end_move = std::chrono::high_resolution_clock::now();
    auto duration_move = std::chrono::duration_cast<std::chrono::microseconds>(end_move - start_move).count();
    std::cout << "【ムーブ代入 (std::move) の結果】\n";
    std::cout << "処理時間: " << duration_move << " マイクロ秒\n";
    std::cout << "move_target のアドレス: " << move_target.data() << " (originalの番地を奪い取った)\n";
    // ムーブされた後の元の変数がどうなっているか確認
    std::cout << "ムーブ後の original_data のアドレス: " << original_data.data() << " (中身を失い空(Null)になった)\n";
    return 0;
}

