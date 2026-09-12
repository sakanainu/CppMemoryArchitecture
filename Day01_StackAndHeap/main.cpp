#include <iostream>

int main()
{
    // ① スタック領域に変数を確保（ローカル変数）
    int stackVar = 100;
    int stackVar2 = 200;
    // ② ヒープ領域に変数を確保（newを使用）
    int* heapVar = new int(200);

    // それぞれのメモリの番地（アドレス）を画面に出力する
    std::cout << "Stack Address : " << &stackVar << std::endl;
    std::cout << "Heap Address  : " << heapVar << std::endl;

    // ヒープは使い終わったら解放する（メモリリーク防止）
    delete heapVar;

    return 0;
}