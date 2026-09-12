#include <iostream>
// virtualを持たない通常のクラス
class NormalEnemy {
    int hp;
    int mp;
public:
    void attack() {
        std::cout << "Normal Attack\n";
    }
};
// virtualを持つクラス (変数は全く同じ)
class VirtualEnemy {
    int hp;
    int mp;
public:
    virtual void attack() {
        std::cout << "Virtual Attack\n";
    }
};
int main() {
    std::cout << "--- Day 14: 仮想関数テーブル(vtable)の物理コスト検証 ---\n\n";
    std::cout << "NormalEnemy のサイズ: " << sizeof(NormalEnemy) << " バイト\n";
    std::cout << "VirtualEnemy のサイズ: " << sizeof(VirtualEnemy) << " バイト\n";
    return 0;
}
