#include <iostream>
#include <array>

// -------------------------------------------------------------
// 実行時に計算される通常の関数
// -------------------------------------------------------------
int CalculateGridSizeRuntime(int width, int height) {
    return width * height * 4; // 例: 1マスあたり4Byteのデータを持つ
}

// -------------------------------------------------------------
// コンパイル時に計算が完了する constexpr 関数
// -------------------------------------------------------------
constexpr int CalculateGridSizeCompileTime(int width, int height) {
    return width * height * 4;
}

int main() {
    std::cout << "[Compile-Time Evaluation : constexpr]\n\n";

    // マップの縦横サイズ（固定値）
    constexpr int FIXED_W = 10;
    constexpr int FIXED_H = 10;

    // =========================================================
    // [検証ポイント] std::array のサイズ指定による評価タイミングの証明
    // std::array の要素数は、テンプレート引数としてコンパイル時に
    // 完全に定数として確定していなければならない仕様を利用する。
    // =========================================================

    // ▼ 検証1：通常の関数の場合
    // 以下の行のコメントアウトを外すとコンパイルエラーとなる。
    // 理由: 関数が「実行時」に評価されるため、コンパイラが事前にサイズを決定できない。
    // std::array<int, CalculateGridSizeRuntime(FIXED_W, FIXED_H)> errorArray; 

    // ▼ 検証2：constexpr 関数の場合
    // コンパイラがビルド中に「10 * 10 * 4 = 400」を計算し、定数として扱うため
    // std::array<int, 400> として正常にコンパイルが通る。
    std::array<int, CalculateGridSizeCompileTime(FIXED_W, FIXED_H)> successArray;

    std::cout << "  Array size resolved at compile time : " << successArray.size() << "\n";

    // プレイヤーの実行環境では、CalculateGridSizeCompileTime の乗算命令は存在せず、
    // 単なる定数「400」として即値がロードされる。

    return 0;
}