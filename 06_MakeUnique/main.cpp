#include <iostream>
#include <memory>
#include <stdexcept>

class TestMemory {
public:
    TestMemory() { std::cout << "  [Allocated] TestMemory\n"; }
    ~TestMemory() { std::cout << "  [Deallocated] TestMemory\n"; }
};

// 意図的に例外（エラー）を発生させる関数
int TriggerException() {
    std::cout << "  [Exception] Runtime error occurred.\n";
    throw std::runtime_error("Crash");
    return 0;
}

// 関数を受け取る側
void ProcessData(std::unique_ptr<TestMemory> p, int errorTrigger) {
    std::cout << "  [Process] Reached target function.\n";
}

int main()
{
    std::cout << "[Evaluation Order & Memory Leak Test]\n";

    std::cout << "\n--- Test 1: std::unique_ptr<T>(new T()) ---\n";
    try {
        // 【危険な書き方】：new を直接引数の中で使っている
        ProcessData(std::unique_ptr<TestMemory>(new TestMemory()), TriggerException());
    }
    catch (...) {
        std::cout << "  [Catch] Exception caught in Test 1.\n";
    }

    std::cout << "\n--- Test 2: std::make_unique<T>() ---\n";
    try {
        // 【安全な書き方】：make_unique を使っている
        ProcessData(std::make_unique<TestMemory>(), TriggerException());
    }
    catch (...) {
        std::cout << "  [Catch] Exception caught in Test 2.\n";
    }

    return 0;
}