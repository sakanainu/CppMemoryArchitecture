#include <iostream>
#include <memory>
// メモリの生成と破棄のタイミングを監視するためのクラス
class TestClass {
public:
    TestClass() { std::cout << "  [実体] メモリに生成されました！\n"; }
    ~TestClass() { std::cout << "  [実体] メモリから破棄(delete)されました！\n"; }
};
int main()
{
    // メインのポインタ（まだ空っぽ）
    std::shared_ptr<TestClass> ptrA;
    std::cout << "--- ブロックに入ります ---\n";
    {
        // ptrB を作り、メモリを確保する (make_unique と同じく make_shared を使用)
        std::shared_ptr<TestClass> ptrB = std::make_shared<TestClass>();
        std::cout << "ptrB のみ参照中。カウント: " << ptrB.use_count() << "\n";
        // ptrA に ptrB を代入して「共有」する
        ptrA = ptrB;
        std::cout << "ptrA に共有しました。カウント: " << ptrB.use_count() << "\n";
        std::cout << "--- ブロックを抜けます (ptrBの寿命が尽きる) ---\n";
    } // ← ここで ptrB という変数はスタックから消滅する
// ブロックを抜けたので ptrB は消滅したが、まだ ptrA が同じ場所を参照している
    std::cout << "ブロック外に出ました。カウント: " << ptrA.use_count() << "\n";
    std::cout << "--- プログラムを終了します (ptrAの寿命も尽きる) ---\n";
    return 0;
} // ← ここで ptrA も消滅し、カウントが 0 になるため、自動で delete が発火する

