/*
 * [検証メモ] Day 21: リソースマネージャの基礎（プールへの直接ロード）
 *
 * [検証内容]
 * テキストファイル(enemies.txt)から座標データを読み込み、
 * 起動時に事前確保した固定長アロケータ（Linear Allocator, 40,000 Byte）へ
 * 中間バッファを介さずに直接ロードする処理を実装。
 *
 * [結果]
 * 6体のデータを491マイクロ秒でロード完了。
 * std::vector等による動的再確保（リアロケーション）や無駄なコピーを発生させず、
 * メモリの断片化（フラグメンテーション）を防ぐことができた。
 *
 * [考察]
 * GEA第7章の「プールベースのリソース割り当て」の最小実装を検証。
 * ストレージI/Oという最も重い処理に対し、メモリの再確保という
 * 二重のペナルティを払わないための、重要な設計の土台となる。
 */


#include <iostream>
#include <fstream>
#include <chrono>

// --- シンプルな固定長アロケータ ---
// ゲーム起動時に1回だけメモリを確保し、以降は一切 new/delete をしない
class LinearAllocator {
public:
    float* memory_block; // 巨大なメモリの塊へのポインタ
    size_t capacity;     // 確保した最大容量
    size_t current_size; // 現在何個までデータを入れたか

    LinearAllocator(size_t max_elements) {
        // OSへの要求（重い処理）は起動時のここだけ！
        memory_block = new float[max_elements];
        capacity = max_elements;
        current_size = 0;
        std::cout << "[システム] " << max_elements * sizeof(float)
            << " バイトのメモリプールを事前確保しました。\n\n";
    }

    ~LinearAllocator() {
        delete[] memory_block;
    }
};

int main() {
    // 1.メモリプールの準備：最大1万体分を事前確保
    LinearAllocator enemyXPool(10000);

    // 2. ストレージ（SSD/HDD）からファイルを開く
    // ※ プロジェクトの実行時ディレクトリ（通常はソースコードと同じ場所）に enemies.txt を置く
    std::ifstream file("enemies.txt");
    if (!file) {
        std::cerr << "エラー: enemies.txt が見つかりません！\n";
        return 1;
    }

    std::cout << "--- ファイル読み込み開始 ---\n";
    auto start = std::chrono::high_resolution_clock::now();

    // 3. ファイルからメモリプールの番地へ直接データを書き込む
    float temp_val;
    // ファイルから数値を読み取り、直接メモリアドレスへ代入する（ゼロコピーのシミュレート）
    while (file >> temp_val && enemyXPool.current_size < enemyXPool.capacity) {
        // 【重要ポイント】
        // std::vector のように「サイズが足りなくなって別の場所へメモリを引っ越し（コピー）する」
        // という無駄なオーバーヘッドが物理的に絶対に発生しない。
        enemyXPool.memory_block[enemyXPool.current_size] = temp_val;
        enemyXPool.current_size++;
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "処理時間: " << duration << " マイクロ秒\n";
    std::cout << enemyXPool.current_size << " 体の敵座標をプールへ直接ロード完了。\n\n";

    // 確認用の出力
    std::cout << "[ロード結果の確認]\n";
    for (size_t i = 0; i < enemyXPool.current_size; ++i) {
        std::cout << "敵[" << i << "] X座標: " << enemyXPool.memory_block[i] << "\n";
    }

    return 0;
}