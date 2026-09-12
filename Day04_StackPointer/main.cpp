#include <iostream>
#include <cstdlib> 


// 孫関数
void funcB() {
    int localB = 30;
    std::cout << "funcB() の変数アドレス : " << &localB << std::endl;
}

// 子関数
void funcA() {
    int localA = 20;
    std::cout << "funcA() の変数アドレス : " << &localA << std::endl;

    // funcAの中から、さらにfuncBを呼び出す
    funcB();
}

// 親関数（ここからスタート）
int main() {
    // コンソールをUTF-8に設定して文字化けを直すおまじない
    system("chcp 65001 > nul");
    int localMain = 10;
    std::cout << "main()  の変数アドレス : " << &localMain << std::endl;

    // mainの中から、funcAを呼び出す
    funcA();

    return 0;
}