#include <iostream>
#include <new> // 配置newを使うために必須
// テスト用のシンプルなクラス
class Enemy {
public:
    int hp;
    // コンストラクタ（生成された時に呼ばれる）
    Enemy() : hp(100) {
        std::cout << "[ハードウェア連動] Enemyが生成されました。HP: " << hp << "\n";
    }
    // デストラクタ（破棄される時に呼ばれる）
    ~Enemy() {
        std::cout << "[ハードウェア連動] Enemyが破棄されました。\n";
    }
};
int main() {
    std::cout << "--- 配置newの実験開始 ---\n";
    // ① 【更地の確保】
        // OSにヒープを要求するのではなく、爆速の「スタック領域」にEnemy1体分のサイズ(バイト)の配列を用意する。
        // これがあなた専用の極小メモリプール（番地）です。
    alignas(Enemy) char memoryPool[sizeof(Enemy)];
    std::cout << "スタック上に " << sizeof(Enemy) << " バイトのメモリプールを確保しました。\n";
    // ② 【配置newの実行】
        // 用意した memoryPool の先頭アドレスに、直接Enemyクラスを構築する。
        // ※「OSさんメモリ探して」という処理が一切発生しません。
    Enemy* myEnemy = new (memoryPool) Enemy();
    // ③ 【使用】
    myEnemy->hp -= 20;
    std::cout << "ダメージを受けた！現在のHP: " << myEnemy->hp << "\n";
    // ④ 【手動での破棄（超重要）】
        // 配置newで作ったオブジェクトは、標準の delete myEnemy; を使ってはいけません。
        // （OSから借りたヒープメモリではないため、OSに返そうとするとクラッシュします）
        // その代わり、デストラクタだけを「手動で」呼び出して、終了処理を行います。
    myEnemy->~Enemy();
    std::cout << "--- 実験終了 ---\n";
    return 0;
}

