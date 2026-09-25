#include <iostream>
#include <memory>

class ClassB; // 前方宣言

class ClassA {
public:
    std::shared_ptr<ClassB> targetB;

    ClassA() { std::cout << "  [Allocated] ClassA\n"; }
    ~ClassA() { std::cout << "  [Deallocated] ClassA\n"; }
};

class ClassB {
public:
    // 危険な実装：両者がshared_ptrを持つと循環参照によりメモリリークが発生する
    // std::shared_ptr<ClassA> targetA; 

    // 安全な実装：参照カウンタを加算しないweak_ptrにより循環参照を断ち切る
    std::weak_ptr<ClassA> targetA;

    ClassB() { std::cout << "  [Allocated] ClassB\n"; }
    ~ClassB() { std::cout << "  [Deallocated] ClassB\n"; }
};

int main() {
    std::cout << "[Circular Reference & std::weak_ptr Observation]\n";

    std::cout << "--- Entering inner scope ---\n";
    {
        std::shared_ptr<ClassA> ptrA = std::make_shared<ClassA>();
        std::shared_ptr<ClassB> ptrB = std::make_shared<ClassB>();

        // 互いに相手を保持させる（循環参照の発生ポイント）
        ptrA->targetB = ptrB;
        ptrB->targetA = ptrA;

        std::cout << "  Mutual reference established.\n";

        // weak_ptrを使用しているため、ptrAのカウントは1のまま維持される
        std::cout << "  ptrA use_count : " << ptrA.use_count() << "\n";
        std::cout << "  ptrB use_count : " << ptrB.use_count() << "\n";

        std::cout << "--- Exiting inner scope ---\n";
    } // ここで両者が安全にスタックから消滅し、デストラクタが発火する

    std::cout << "--- Exiting main scope ---\n";
    return 0;
}