#include <iostream>

// コンパイラのインライン展開を意図的に防ぎ、
// Call命令と純粋なAdd命令のアセンブリを観察するための関数
__declspec(noinline) int CalculateSum(int a, int b)
{
    return a + b;
}

int main()
{
    // Releaseビルドにおける定数畳み込み（コンパイル時計算）を防ぐため、
    // volatile修飾子をつけて必ずメモリからレジスタ（eax/ecx等）へフェッチさせる
    volatile int a = 10;
    volatile int b = 20;

    // 関数呼び出し（アセンブリ上の 'call' 命令の確認用）
    int result = CalculateSum(a, b);

    std::cout << "[Disassembly Observation]\n";
    std::cout << "Result : " << result << "\n";

    return 0;
}