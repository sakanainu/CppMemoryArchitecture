#include <iostream>

// パターンA：変数を適当な順番で並べた構造体
struct BadStruct {
    char a;   // 1バイト
    double b; // 8バイト
    int c;    // 4バイト
};

// パターンB：変数をサイズの大きい順に綺麗に並べた構造体
struct GoodStruct {
    double b; // 8バイト
    int c;    // 4バイト
    char a;   // 1バイト
};

int main()
{
    // 中身の変数の種類は全く同じなのに、全体のサイズはどうなるか？
    std::cout << "BadStruct Size  : " << sizeof(BadStruct) << " bytes\n";
    std::cout << "GoodStruct Size : " << sizeof(GoodStruct) << " bytes\n";

    return 0;
}