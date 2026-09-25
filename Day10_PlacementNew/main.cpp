#include <iostream>
#include <new> // 配置new (placement new) に必須

class Enemy {
public:
    int hp;

    Enemy() : hp(100) {
        std::cout << "  [Constructed] Enemy at " << this << ". HP: " << hp << "\n";
    }

    ~Enemy() {
        std::cout << "  [Destructed] Enemy at " << this << ".\n";
    }
};

int main() {
    std::cout << "[Placement New & OS Memory Bypass Observation]\n";

    // 1. 【メモリ領域の事前確保】
    // OSにヒープを要求するのではなく、スタック領域に直接バッファを確保。
    // alignasを用いてCPU境界を揃え、OSを介さない極小のメモリプールとする。
    alignas(Enemy) char memoryPool[sizeof(Enemy)];
    std::cout << "  Pre-allocated " << sizeof(Enemy) << " bytes buffer on stack.\n";

    // 2. 【配置newの実行】
    // 事前確保した memoryPool の先頭アドレスへ直接オブジェクトを構築する。
    // OS側の動的検索（空きメモリ探し）コストを完全にゼロにできる。
    std::cout << "  Executing placement new...\n";
    Enemy* myEnemy = new (memoryPool) Enemy();

    // 3. 【使用】
    myEnemy->hp -= 20;
    std::cout << "  Enemy state updated. Current HP: " << myEnemy->hp << "\n";

    // 4. 【明示的なデストラクタ呼び出し】
    // OSの標準ヒープから借りたメモリではないため、'delete' を呼ぶとクラッシュする。
    // 領域自体はスタックの寿命に任せ、オブジェクトの終了処理のみを手動で発火させる。
    std::cout << "  Calling destructor explicitly...\n";
    myEnemy->~Enemy();

    return 0;
}
