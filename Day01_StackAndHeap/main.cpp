#include <iostream>

int main()
{
    // スタック領域の連続的なメモリアドレス配置（空間的局所性）を確認
    int stackVar1 = 100;
    int stackVar2 = 200;

    // グローバルヒープ領域での動的割り当て
    int* heapVar = new int(300);

    // スタック空間とヒープ空間の物理的なアドレスの乖離を可視化
    std::cout << "[Memory Layout Observation]\n";
    std::cout << "Stack Address 1 : " << &stackVar1 << "\n";
    std::cout << "Stack Address 2 : " << &stackVar2 << "\n";
    std::cout << "Heap Address    : " << heapVar << "\n";

    delete heapVar;

    return 0;
}