#include <iostream>

// 仮想関数を持たない通常のクラス (vptrなし)
class NormalEnemy {
    int hp;
    int mp;
public:
    void attack() {
        std::cout << "  Normal Attack\n";
    }
};

// 仮想関数を持つクラス (変数の構成は全く同じ)
class VirtualEnemy {
    int hp;
    int mp;
public:
    virtual void attack() {
        std::cout << "  Virtual Attack\n";
    }
};

int main() {
    std::cout << "[Virtual Function Table (vtable) Overhead Validation]\n\n";

    // x64アーキテクチャ(64ビット)での物理サイズの差異を検証
    std::cout << "  Size of NormalEnemy  : " << sizeof(NormalEnemy) << " bytes\n";

    // virtualキーワードが付与されると、コンパイラが自動的に
    // 仮想関数テーブルへのポインタ(vptr: 8バイト)をインスタンスに埋め込む
    std::cout << "  Size of VirtualEnemy : " << sizeof(VirtualEnemy) << " bytes\n";

    return 0;
}