#include <iostream>

// 深さ2のスタックフレーム
void ObserveStackFrameDepth2() {
    int localVarDepth2 = 30;
    std::cout << "Depth 2 (Frame 2) Address : " << &localVarDepth2 << "\n";
}

// 深さ1のスタックフレーム
void ObserveStackFrameDepth1() {
    int localVarDepth1 = 20;
    std::cout << "Depth 1 (Frame 1) Address : " << &localVarDepth1 << "\n";

    // ネストした関数呼び出し
    ObserveStackFrameDepth2();
}

int main() {
    // メイン関数のスタックフレーム
    int localMain = 10;

    std::cout << "[Stack Pointer Tracking]\n";
    std::cout << "Main (Base Frame) Address : " << &localMain << "\n";

    // 関数呼び出しチェーンの開始
    ObserveStackFrameDepth1();

    return 0;
}