/*
 * =========================================================
 * Day 18: SoA (Structure of Arrays) によるメモリ帯域の最適化
 * =========================================================
 *
 * [検証環境]
 * CPU       : AMD Ryzen 9 9950X3D
 *
 * [計測結果 (DATA_SIZE = 10,000,000)]
 * AoS 処理時間 : 32006 マイクロ秒 (Day 17)
 * SoA 処理時間 : 23374 マイクロ秒 (Day 18)
 *
 * [考察]
 * 計算ロジックは全く同じであるにも関わらず、データレイアウトを
 * SoAへ変更しただけで約1.37倍の高速化が物理的に確認された。
 * キャッシュライン(64Byte)にX座標(4Byte×16個)が隙間なく
 * パッキングされることで、メインメモリからのフェッチ帯域を
 * 100%無駄なく使い切り、CPUのストールを劇的に削減できている。
 *
 * 現代のゲームエンジンにおけるデータ指向設計の重要性と、
 * SIMD(AVX)へデータを流し込むための土台となる構造が実証された。
 * =========================================================
 */


#include <iostream>
#include <vector>
#include <chrono>

// SoA (Structure of Arrays) の定義：データ指向設計
struct EnemySystem {
    std::vector<float> x;
    std::vector<float> y;
    std::vector<float> z;
    std::vector<int> hp;
};

int main() {
    // Day 17と全く同じ条件（1000万体）で比較
    const int DATA_SIZE = 10000000;

    EnemySystem enemies;

    std::cout << "メモリ確保中...\n";
    // 成分ごとに独立した配列を確保
    enemies.x.resize(DATA_SIZE, 0.0f);
    enemies.y.resize(DATA_SIZE, 0.0f);
    enemies.z.resize(DATA_SIZE, 0.0f);
    enemies.hp.resize(DATA_SIZE, 100);

    std::cout << "計測開始...\n";

    auto start = std::chrono::high_resolution_clock::now();

    // X座標だけを更新する
    // 【検証ポイント】
    // 運ばれてくる64バイト(キャッシュライン)の中身は全てX座標(16個分)で埋め尽くされている。
    // そのため、ゴミデータの運搬によるストールが一切発生しない。
    for (int i = 0; i < DATA_SIZE; ++i) {
        enemies.x[i] += 1.0f;
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "--- Day 18: SoA (データ指向設計) 計測 ---\n";
    std::cout << "処理時間: " << duration << " マイクロ秒\n";

    // 最適化によるループ削除を防ぐダミー出力
    std::cout << "(Dummy Output: " << enemies.x[DATA_SIZE - 1] << ")\n";

    return 0;
}