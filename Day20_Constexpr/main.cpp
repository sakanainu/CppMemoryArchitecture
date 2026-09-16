/*
 * [検証メモ] Day 20: constexpr による事前計算と実行時負荷の削減
 *
 * [検証内容]
 * std::arrayのサイズ指定を利用し、constexpr関数によるコンパイル時計算を検証。
 *
 * [結果]
 * 実行時関数(CalculateGridSizeRuntime)を配列サイズに指定した場合は、
 * 定数値として評価されず想定通りコンパイルエラーが発生。
 * constexpr関数を使用した場合はコンパイルが通り、
 * 実行時にはすでに計算済みの定数(400)としてメモリに確保された。
 *
 * [考察]
 * 実行時に動的に変化しない値（最大要素数、固定のマップサイズ等）は、
 * constexprを用いてビルド時に確定させることで、プレイヤー環境での
 * CPUサイクルの浪費を物理的にゼロにできる。
 * 今後のシステム設計において、固定値や事前計算テーブルにはこれを標準適用する。
 */

#include <iostream>
#include <array>

// -------------------------------------------------------------
// ① 実行時に計算される普通の関数
// -------------------------------------------------------------
int CalculateGridSizeRuntime(int width, int height) {
    return width * height * 4; // 例: 1マスあたり4Byteのデータを持つ
}

// -------------------------------------------------------------
// ② コンパイル時に計算が終わる constexpr 関数
// -------------------------------------------------------------
constexpr int CalculateGridSizeCompileTime(int width, int height) {
    return width * height * 4;
}

int main() {
    // マップの縦横サイズ（固定値）
    constexpr int FIXED_W = 10;
    constexpr int FIXED_H = 10;

    // =========================================================
    // [検証ポイント] std::array のサイズ指定
    // std::array は、コンパイル時にサイズが「定数」として
    // 100%確定していなければエラーになるという厳しい仕様を持つ。
    // =========================================================

    // ▼ 実験1：普通の関数を使うとどうなるか？
    // 以下の行のコメントアウト（//）を外すと、赤い波線が出てコンパイルエラーになる。
    // 理由: 関数が「実行時」に計算されるため、コンパイラが事前にサイズを決定できないため。
    // std::array<int, CalculateGridSizeRuntime(FIXED_W, FIXED_H)> errorArray; 

    // ▼ 実験2：constexpr 関数を使うとどうなるか確認
    // コンパイラがビルド中に「10 * 10 * 4 = 400」を計算し、コードを
    // std::array<int, 400> に置き換えてくれるため、正常にコンパイルが通る。
    std::array<int, CalculateGridSizeCompileTime(FIXED_W, FIXED_H)> successArray;


    std::cout << "--- Day 20: constexpr の検証 ---\n";
    std::cout << "コンパイル時に確定した配列サイズ: " << successArray.size() << "\n";

    // 【重要】
    // プレイヤーのPC（実行時）では、CalculateGridSizeCompileTime 関数の
    // 掛け算は一切実行されない。単に「400」という数値が読み込まれる。

    return 0;
}