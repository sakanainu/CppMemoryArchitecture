/*
 * =========================================================
 * Day 17: AoS (Array of Structures) によるメモリ帯域浪費の検証
 * =========================================================
 *
 * [検証環境]
 * CPU       : AMD Ryzen 9 9950X3D
 *
 * [計測結果 (DATA_SIZE = 10,000,000 / 構造体サイズ 64Byte)]
 * AoS 処理時間 : 32006 マイクロ秒
 *
 * [考察]
 * 巨大なL3キャッシュ(128MB)を意図的に溢れさせる約640MBのデータセットを使用。
 * X座標(4Byte)の更新のみを行いたいにも関わらず、AoS配置であるため
 * キャッシュライン(64Byte)の残り60Byteに不要なデータが混入。
 * メインメモリからのフェッチ帯域の約94%を浪費し、ストールを引き起こしている。
 * =========================================================
 */

#include <iostream>
#include <vector>
#include <chrono>
#include <string>

// AoS (Array of Structures) の定義：典型的なオブジェクト指向の書き方
struct GameObjectAoS {
    float x, y, z;      // 今回計算で使いたいデータ (12バイト)

    // 以下、今回のX座標の計算には全く使わない無駄なデータ群
    int hp;
    int mp;
    char name[32];      // キャッシュラインを圧迫するためのダミー
    bool isActive;
    float dummyData[4]; // さらにサイズを膨らませる
};

int main() {
    // 巨大なL3キャッシュを突破してメインメモリへアクセスさせるため、1000万個の配列を作成
    const int DATA_SIZE = 10000000;

    std::cout << "メモリ確保中...\n";
    std::vector<GameObjectAoS> objects(DATA_SIZE);

    // 初期化（すべて0）
    for (int i = 0; i < DATA_SIZE; ++i) {
        objects[i].x = 0.0f;
    }

    std::cout << "計測開始...\n";

    // --- 計測スタート ---
    auto start = std::chrono::high_resolution_clock::now();

    // X座標だけを更新する
    // ※CPUはX座標だけ欲しいのに、周辺のnameやhpも強制的に64バイトの塊として持ってくる
    for (int i = 0; i < DATA_SIZE; ++i) {
        objects[i].x += 1.0f;
    }

    // --- 計測ストップ ---
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "--- Day 17: AoS (オブジェクト指向配置) 計測 ---\n";
    std::cout << "処理時間: " << duration << " マイクロ秒\n";

    // 最適化によるループ削除を防ぐためのダミー出力
    std::cout << "(Dummy Output: " << objects[DATA_SIZE - 1].x << ")\n";

    return 0;
}