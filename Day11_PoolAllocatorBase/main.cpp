#include <iostream>
#include <new>
// L1キャッシュの読み込み単位に合わせた64バイトのクラス
class Enemy {
public:
    int hp;
    int dummyData[15]; // サイズを64バイトにするための詰め物（4バイト×15）
    Enemy(int initialHp) : hp(initialHp) {
        std::cout << "  -> [配置new実行] Enemy生成 (アドレス: " << this << ")\n";
    }
    ~Enemy() {
        std::cout << "  -> [デストラクタ実行] Enemy破棄 (アドレス: " << this << ")\n";
    }
};
class FreeListPool {
private:
    static const int POOL_SIZE = 3;
    // 【土地】64バイト × 3体分 = 192バイトの連続した更地
    alignas(Enemy) char memoryBlock[sizeof(Enemy) * POOL_SIZE];
    // システムが唯一持っている「次の空き地」を示すメモ帳（ポインタ）
    void* nextFree;
public:
    FreeListPool() {
        std::cout << "【初期化】フリーリスト（数珠つなぎ）を構築します\n";
        char* current = memoryBlock;
        for (int i = 0; i < POOL_SIZE - 1; ++i) {
            // 使っていない空き地（ただのバイト配列）に、無理やり「次の番地」を書き込む
            void** addressPtr = reinterpret_cast<void**>(current);
            *addressPtr = current + sizeof(Enemy);
            std::cout << "  区画 " << i << " に次の番地を書き込みました。\n";
            current += sizeof(Enemy);
        }
        // 最後の区画には nullptr (行き止まり) を書く
        void** lastPtr = reinterpret_cast<void**>(current);
        *lastPtr = nullptr;
        std::cout << "  最後の区画に行き止まり(nullptr)を書き込みました。\n\n";
        nextFree = memoryBlock; // 最初の空き地をセット
    }
    Enemy* allocate(int hp) {
        if (nextFree == nullptr) {
            std::cout << "[エラー] プールが空です！\n";
            return nullptr;
        }
        // 1. 今の空き地のアドレスを確保
        void* assignedAddress = nextFree;
        // 2. 空き地に書かれている「次のポインタ」を読み取って、システムのメモ帳を更新
        void** nextAddressInBlock = reinterpret_cast<void**>(assignedAddress);
        nextFree = *nextAddressInBlock;
        // 3. 確保したアドレスにEnemyのデータを「上書き」して生成
                // ※この瞬間、空き地に書かれていたポインタは容赦なくEnemyデータで上書き消去されます
        return new (assignedAddress) Enemy(hp);
    }
    void deallocate(Enemy* enemy) {
        // 1. Enemyの終了処理
        enemy->~Enemy();
        // 2. 空き地になったこの番地に、現在システムが把握している「次の空き地」を書き込む
        void** returnedAddress = reinterpret_cast<void**>(enemy);
        *returnedAddress = nextFree;
        // 3. システムのメモ帳を、今返却されたこの番地に更新する
        nextFree = enemy;
    }
};
int main() {
    FreeListPool pool;
    std::cout << "【テスト1】敵を2体生成（割り当て）\n";
    Enemy* e1 = pool.allocate(100);
    Enemy* e2 = pool.allocate(200);
    std::cout << "\n【テスト2】敵1を倒す（解放）\n";
    pool.deallocate(e1);
    std::cout << "\n【テスト3】新しい敵を生成（再利用の確認）\n";
    // ここで生成されるアドレスが、直前に倒した「e1」と完全に同じになるか注目してください
    Enemy* e3 = pool.allocate(300);
    return 0;
}

