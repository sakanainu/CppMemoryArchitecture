#include <iostream>
#include <new>

// L1キャッシュライン（64バイト）に合わせたサイズ設計
class Enemy {
public:
    int hp;
    int dummyData[15]; // サイズ調整用パディング

    Enemy(int initialHp) : hp(initialHp) {
        std::cout << "    [Placement New] Enemy allocated at " << this << " (HP: " << hp << ")\n";
    }
    ~Enemy() {
        std::cout << "    [Destructor] Enemy deallocated at " << this << "\n";
    }
};

class FreeListPool {
private:
    static const int POOL_SIZE = 3;
    // 64バイト × 3体 = 192バイトの連続したバッファを確保
    alignas(Enemy) char memoryBlock[sizeof(Enemy) * POOL_SIZE];

    // 次の空きブロックを指すポインタ（フリーリストの先頭）
    void* nextFree;

public:
    FreeListPool() {
        std::cout << "  [Init] Building intrusive free list...\n";
        char* current = memoryBlock;
        for (int i = 0; i < POOL_SIZE - 1; ++i) {
            // 空きブロックの先頭をポインタ型として扱い、次のブロックのアドレスを書き込む
            void** addressPtr = reinterpret_cast<void**>(current);
            *addressPtr = current + sizeof(Enemy);
            std::cout << "    Linked block " << i << " to next.\n";
            current += sizeof(Enemy);
        }
        // 最後のブロックには終端（nullptr）を書き込む
        void** lastPtr = reinterpret_cast<void**>(current);
        *lastPtr = nullptr;
        std::cout << "    Linked last block to nullptr.\n\n";

        nextFree = memoryBlock;
    }

    Enemy* allocate(int hp) {
        if (nextFree == nullptr) {
            std::cout << "  [Error] Pool exhausted.\n";
            return nullptr;
        }

        // 1. 現在の空きブロックを割り当て用に確保
        void* assignedAddress = nextFree;

        // 2. ブロック内に書き込まれていた「次の空きアドレス」を読み取り、フリーリストの先頭を更新
        void** nextAddressInBlock = reinterpret_cast<void**>(assignedAddress);
        nextFree = *nextAddressInBlock;

        // 3. 確保したアドレスで配置newを実行（書き込まれていたポインタはEnemyデータで上書きされる）
        return new (assignedAddress) Enemy(hp);
    }

    void deallocate(Enemy* enemy) {
        // 1. オブジェクトの終了処理（メモリ領域はそのまま）
        enemy->~Enemy();

        // 2. 返却されたブロックに、現在のフリーリストの先頭アドレスを書き込む
        void** returnedAddress = reinterpret_cast<void**>(enemy);
        *returnedAddress = nextFree;

        // 3. フリーリストの先頭を、今返却されたブロックに更新
        nextFree = enemy;
    }
};

int main() {
    std::cout << "[Free List Pool Allocator Observation]\n\n";

    FreeListPool pool;

    std::cout << "--- Test 1: Allocate 2 objects ---\n";
    Enemy* e1 = pool.allocate(100);
    Enemy* e2 = pool.allocate(200);

    std::cout << "\n--- Test 2: Deallocate 1st object ---\n";
    pool.deallocate(e1);

    std::cout << "\n--- Test 3: Allocate new object (Verify reuse) ---\n";
    // 割り当てられるアドレスが、直前に解放した e1 と完全に一致することを確認
    Enemy* e3 = pool.allocate(300);

    return 0;
}