#include <iostream>

// パディングが多く発生するデータレイアウト
struct UnalignedData {
    char flag;     // 1 byte
    // (7 bytes padding)
    double value;  // 8 bytes
    int id;        // 4 bytes
    // (4 bytes padding)
}; // 計: 24 bytes

// メモリアライメントを考慮したデータレイアウト
struct AlignedData {
    double value;  // 8 bytes
    int id;        // 4 bytes
    char flag;     // 1 byte
    // (3 bytes padding)
}; // 計: 16 bytes

int main()
{
    std::cout << "[Memory Alignment Observation]\n";
    std::cout << "UnalignedData Size : " << sizeof(UnalignedData) << " bytes\n";
    std::cout << "AlignedData Size   : " << sizeof(AlignedData) << " bytes\n";

    return 0;
}