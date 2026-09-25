#include <iostream>
#include <cstdint>

class AlignedAllocator {
public:
    // アラインメント（特定の倍数番地）されたメモリを強制的に確保する
    static void* AllocateAligned(size_t bytes, size_t alignment) {
        // 最悪のズレを想定し、「必要なサイズ ＋ アラインメント幅」を多めに確保
        size_t totalBytes = bytes + alignment;
        uint8_t* rawMemory = new uint8_t[totalBytes];

        // アドレスを整数に変換し、ビット演算で正しい境界アドレスへ切り上げる
        uintptr_t rawAddress = reinterpret_cast<uintptr_t>(rawMemory);
        size_t mask = alignment - 1;
        uintptr_t alignedAddress = (rawAddress + mask) & ~mask;
        uint8_t* alignedMemory = reinterpret_cast<uint8_t*>(alignedAddress);

        // 偶然最初から揃っていた場合でも、シフト量を記録する隙間を確保するため1ブロック分ズラす
        if (alignedMemory == rawMemory) {
            alignedMemory += alignment;
        }

        // どれだけズラしたか（シフト量）を計算し、アラインされた番地の「1バイト手前」に隠し持たせる
        ptrdiff_t shift = alignedMemory - rawMemory;
        alignedMemory[-1] = static_cast<uint8_t>(shift & 0xFF);

        std::cout << "  [Allocate] OS Raw Address     : " << (void*)rawMemory << "\n";
        std::cout << "  [Allocate] Aligned Address    : " << (void*)alignedMemory << "\n";
        std::cout << "             (Shift offset " << shift << " bytes hidden just behind)\n";

        return alignedMemory; // ズラした後の「綺麗な番地」だけをクライアント側に渡す
    }

    // メモリを解放する
    static void FreeAligned(void* ptr) {
        if (!ptr) return;
        uint8_t* alignedMemory = static_cast<uint8_t*>(ptr);

        // 1バイト手前に隠しておいた「シフト量」を読み取る
        ptrdiff_t shift = alignedMemory[-1];
        if (shift == 0) shift = 256; // 8ビットの限界(256)に対する特例処理

        // 生のアドレスを逆算して復元
        uint8_t* rawMemory = alignedMemory - shift;

        std::cout << "  [Free] Restored Raw Address   : " << (void*)rawMemory << "\n";

        // OSに返す時は、必ず最初に確保した生アドレスを渡す
        delete[] rawMemory;
    }
};

int main() {
    std::cout << "[Memory Alignment Allocator Observation]\n\n";

    // PS5のDMA転送等で要求される厳しいハードウェア制約「128バイト境界」をエミュレートする
    // (128の倍数 = 16進数で下2桁が必ず 00 か 80 になることを確認する)
    std::cout << "--- Testing 128-byte alignment (e.g. DMA transfers) ---\n";
    void* ptr = AlignedAllocator::AllocateAligned(100, 128);

    std::cout << "\n--- Deallocation Process ---\n";
    AlignedAllocator::FreeAligned(ptr);

    return 0;
}