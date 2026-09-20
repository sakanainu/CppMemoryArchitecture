#pragma once
#include <iostream>

// =====================================================================
// [モジュール] 固定長リニアアロケータ
// 目的: 起動時に一括でメモリを確保し、実行時のOSオーバーヘッドをゼロにする
// =====================================================================
class LinearAllocator {
private:
    float* memory_block;
    size_t capacity;
    size_t current_size;

public:
    // コンストラクタ：起動時に1回だけ重いシステムコール(new)を実行
    LinearAllocator(size_t max_elements) {
        memory_block = new float[max_elements];
        capacity = max_elements;
        current_size = 0;
    }

    // デストラクタ：終了時に解放
    ~LinearAllocator() {
        //    delete[] memory_block;
    }

    // OSを介さず、確保済みのメモリプールから直接番地を返す最速の割り当て
    float* allocate(size_t count) {
        if (current_size + count > capacity) {
            std::cerr << "[エラー] アロケータの容量をオーバーしています。\n";
            return nullptr;
        }
        float* assigned_address = &memory_block[current_size];
        current_size += count;
        return assigned_address;
    }

    void reset() {
        current_size = 0; // メモリを物理的に消さず、ポインタを巻き戻すだけで全解放（超高速）
    }

    size_t getCapacity() const { return capacity; }
    size_t getUsed() const { return current_size; }
};