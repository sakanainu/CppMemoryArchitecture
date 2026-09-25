#include <iostream>
#include <memory>

// メモリの確保と解放をトラッキングするための検証用構造体
struct TrackedResource {
    int value;

    TrackedResource(int val) : value(val) {
        std::cout << "  [Allocated] Resource\n";
    }
    ~TrackedResource() {
        std::cout << "  [Deallocated] Resource\n";
    }
};

int main()
{
    std::cout << "[RAII Observation : std::unique_ptr]\n";

    {
        std::cout << "--- Entering scope ---\n";

        // 生の new を用いた std::unique_ptr の初期化検証
        std::unique_ptr<TrackedResource> smartPtr(new TrackedResource(200));

        // アドレスと値の出力検証
        std::cout << "  Smart pointer address : " << smartPtr.get() << "\n";
        std::cout << "  Stored value          : " << smartPtr->value << "\n";

        std::cout << "--- Exiting scope ---\n";
    }

    std::cout << "Memory safely deallocated by RAII.\n";
    return 0;
}