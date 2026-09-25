#include <iostream>
#include <bitset>
#include <vector>

// =========================================================
// 1. D型フリップフロップ (DFF: 1ビット記憶素子)
// クロックの立ち上がりエッジで入力(D)を保持(Q)するトランジスタ挙動のモック
// =========================================================
class DFlipFlop {
private:
    bool state; // シリコン上の電荷状態（0 or 1）

public:
    DFlipFlop() : state(false) {}

    // クロックパルス入力時の物理挙動
    // loadピン（Write Enable）がHigh(true)の時のみ、新しい入力をラッチする
    void clockEdge(bool inputD, bool load) {
        if (load) {
            state = inputD;
        }
    }

    // 現在の状態(Q)を常時出力
    bool out() const {
        return state;
    }
};

// =========================================================
// 2. 8ビット・レジスタ (DFFの並列化)
// =========================================================
class Register8Bit {
private:
    DFlipFlop dffs[8];

public:
    void clockEdge(std::bitset<8> inputD, bool load) {
        // 8個のDFFすべてにクロックとLoad信号を並列分配
        for (int i = 0; i < 8; ++i) {
            dffs[i].clockEdge(inputD[i], load);
        }
    }

    std::bitset<8> out() const {
        std::bitset<8> val;
        for (int i = 0; i < 8; ++i) {
            val[i] = dffs[i].out(); // 8本のピンから電位を読み取る
        }
        return val;
    }
};

// =========================================================
// 3. RAM (レジスタ配列とアドレスデコーダ)
// =========================================================
class RAM {
private:
    std::vector<Register8Bit> memory_array;

public:
    RAM(size_t size) {
        memory_array.resize(size);
    }

    // ソフトウェアにおける「メモリアクセス(ポインタ)」の物理層シミュレート
    std::bitset<8> access(size_t address, std::bitset<8> inputD, bool load) {

        // アドレスデコーダの再現
        // 指定されたアドレスのレジスタに対してのみ load 信号を true にし、クロックエッジを入力する
        for (size_t i = 0; i < memory_array.size(); ++i) {
            bool target_load = load && (i == address);
            memory_array[i].clockEdge(inputD, target_load);
        }

        // 指定されたアドレスのレジスタ状態（データバスの電位）を出力
        return memory_array[address].out();
    }
};

int main() {
    std::cout << "[Hardware Simulation : DFF to RAM Architecture]\n\n";

    // 4バイト（4つの8ビットレジスタ）の極小メモリ空間を構築
    RAM myRam(4);

    size_t targetAddress = 2;
    std::bitset<8> dataToWrite("10101010");

    std::cout << "  [Write Operation]\n";
    std::cout << "    Target Address : " << targetAddress << "\n";
    std::cout << "    Data to Write  : " << dataToWrite << "\n";
    std::cout << "    -> Asserting Write Enable and sending clock edge...\n\n";

    // load = true として書き込みアクセス（ポインタへの代入 *ptr = value に相当）
    myRam.access(targetAddress, dataToWrite, true);

    std::cout << "  [Read Operation]\n";
    // load = false として読み出しアクセス（ポインタからの値取得に相当）
    std::bitset<8> readData = myRam.access(targetAddress, std::bitset<8>(0), false);

    std::cout << "    Result Data    : " << readData << "\n";

    return 0;
}