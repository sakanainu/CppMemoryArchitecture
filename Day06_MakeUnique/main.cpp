#include <iostream>
#include <memory>
#include <stdexcept>
#include <windows.h>

class TestMemory {
public:
    TestMemory() { std::cout << "  [実体] メモリ確保 (new成功)\n"; }
    ~TestMemory() { std::cout << "  [実体] メモリ解放 (delete成功)\n"; }
};

// 意図的に例外（エラー）を発生させる関数
int throwError() {
    std::cout << "  [例外] 途中でエラーが発生しました！\n";
    throw std::runtime_error("Crash!");
    return 0;
}

// 関数を受け取る側
void sampleFunction(std::unique_ptr<TestMemory> p, int errorTrigger) {
    std::cout << "  関数に到達しました。\n";
}

int main()
{
    // 文字化け対策
    SetConsoleOutputCP(CP_UTF8);

    std::cout << "--- 検証開始 ---\n";
    try {
        // 【危険な書き方】：new を直接引数の中で使っている
        sampleFunction(std::unique_ptr<TestMemory>(new TestMemory()), throwError());
    }
    catch (...) {
        std::cout << "  [キャッチ] エラーを回収しました。\n";
    }
    std::cout << "--- 検証終了 ---\n";
    return 0;
}
