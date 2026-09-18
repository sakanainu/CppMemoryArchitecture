#include <iostream>
#include <bitset>
#include <vector>

// =========================================================
// ① D型フリップフロップ (DFF: 1ビットの記憶素子)
// トランジスタで構成され、クロックの立ち上がりエッジで入力(D)を保持(Q)する
// =========================================================
class DFlipFlop {
private:
    bool state; // シリコン上の電荷（0 or 1）

public:
    DFlipFlop() : state(false) {}

    // クロックが立ち上がった瞬間の物理挙動
    // loadピン（Write Enable）がHigh(true)の時だけ、新しい入力をラッチする
    void clockEdge(bool inputD, bool load) {
        if (load) {
            state = inputD; // ゲートが開き、状態が更新される
        }
    }

    // 常に現在の状態(Q)を出力し続ける
    bool out() const {
        return state;
    }
};

// =========================================================
// ② 8ビット・レジスタ (DFFを8個並べたもの)
// =========================================================
class Register8Bit {
private:
    DFlipFlop dffs[8]; // 8個のフリップフロップ（1バイト）

public:
    void clockEdge(std::bitset<8> inputD, bool load) {
        // 8個のDFFすべてに同じクロックとLoad信号を分配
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
// ③ RAM (レジスタの集合体とアドレスデコーダ)
// =========================================================
class RAM {
private:
    std::vector<Register8Bit> memory_array;

public:
    RAM(size_t size) {
        memory_array.resize(size);
    }

    // C++の「ポインタ（アドレス）」がハードウェアでどう動くかの再現
    // address: どのレジスタの線をアクティブにするか（デコーダ）
    // inputD:  書き込みたいデータ
    // load:    Write Enableピン
    std::bitset<8> access(size_t address, std::bitset<8> inputD, bool load) {

        // 【ハードウェアの物理的な真実】
        // C++で「ポインタに値を入れる (*ptr = value;)」という行為は、
        // 内部的には指定されたアドレス(address)のレジスタにだけ、
        // load信号(Write Enable)の電圧をHigh(true)にしてクロックを打ち込む行為です。

        for (size_t i = 0; i < memory_array.size(); ++i) {
            // 指定されたアドレスのレジスタだけ load 信号を true にしてクロックエッジを叩く
            bool target_load = load && (i == address);
            memory_array[i].clockEdge(inputD, target_load);
        }

        // 指定されたアドレスのレジスタの状態を出力する
        return memory_array[address].out();
    }
};

int main() {
    std::cout << "--- Day 22: C++で学ぶシリコン上の物理挙動 ---\n\n";

    // 4バイト（4つの8ビットレジスタ）の極小メモリを構築
    RAM myRam(4);

    // アドレス 2 (3番目のレジスタ) に、2進数「10101010」を書き込む (C++の *ptr = 170 相当)
    size_t targetAddress = 2;
    std::bitset<8> dataToWrite("10101010");

    std::cout << "[クロックエッジ発生] アドレス " << targetAddress << " に " << dataToWrite << " を書き込みます。\n";

    // load = true としてアクセス（書き込み）
    myRam.access(targetAddress, dataToWrite, true);

    // 書き込んだ後、同じアドレスからデータを読み出す (load = false)
    std::bitset<8> readData = myRam.access(targetAddress, std::bitset<8>(0), false);

    std::cout << "[読み出し結果]       アドレス " << targetAddress << " の値: " << readData << "\n";

    return 0;
}