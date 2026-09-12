#include <iostream>
#include <memory>

class ClassB; // クラスBが後で登場することをコンパイラに教える

// クラスAの設計図
class ClassA {
public:
    std::shared_ptr<ClassB> targetB; // クラスBを「共有（カウントを加算）」で持つ
    ClassA() { std::cout << "  ClassA が生成されました\n"; }
    ~ClassA() { std::cout << "  ClassA が破棄されました！(delete成功)\n"; }
};

// クラスBの設計図
class ClassB {
public:
//    std::shared_ptr<ClassA> targetA; // クラスAを「共有（カウントを加算）」で持つ
    std::weak_ptr<ClassA> targetA;
    ClassB() { std::cout << "  ClassB が生成されました\n"; }
    ~ClassB() { std::cout << "  ClassB が破棄されました！(delete成功)\n"; }
};

int main() {
    std::cout << "--- メイン処理開始 ---\n";

    { // ブロック開始
        // 1. それぞれを生成する
        std::shared_ptr<ClassA> ptrA = std::make_shared<ClassA>();
        std::shared_ptr<ClassB> ptrB = std::make_shared<ClassB>();

        // 2. 互いに相手を「共有」で持たせる（循環参照の発生）
        ptrA->targetB = ptrB;
        ptrB->targetA = ptrA;

        std::cout << "--- ブロックを抜けます ---\n";
    } // ブロック終了。ここで ptrA と ptrB はスタックから消えるはずだが...

    std::cout << "--- メイン処理終了 ---\n";
    return 0;
}