#include <iostream>
#include <memory>

struct TrackedResource {
    TrackedResource() { std::cout << "  [Allocated] Resource\n"; }
    ~TrackedResource() { std::cout << "  [Deallocated] Resource\n"; }
};

int main()
{
    std::cout << "[Reference Counting Observation : std::shared_ptr]\n";

    std::shared_ptr<TrackedResource> ptrA;

    std::cout << "--- Entering inner scope ---\n";
    {
        std::shared_ptr<TrackedResource> ptrB = std::make_shared<TrackedResource>();
        std::cout << "  ptrB initialized. count : " << ptrB.use_count() << "\n";

        // ポインタの共有（コピー）
        ptrA = ptrB;
        std::cout << "  Shared with ptrA. count : " << ptrB.use_count() << "\n";

        std::cout << "--- Exiting inner scope ---\n";
    }

    // インナースコープを抜けた後のカウンタ推移を確認
    std::cout << "  Outer scope. ptrA count : " << ptrA.use_count() << "\n";

    std::cout << "--- Exiting main scope ---\n";

    return 0;
}
