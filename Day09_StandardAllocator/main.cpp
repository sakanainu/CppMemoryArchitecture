#include <iostream>
#include <chrono> // 時間計測用のライブラリ

int main() {
	// 計測スタート
	auto start = std::chrono::high_resolution_clock::now();

	// 100万回、ヒープ領域を確保しては捨てる（OSに毎回お願いする）
	for (int i = 0; i < 1000000; ++i) {
		int* ptr = new int(i);
		delete ptr;
	}

	// 計測ストップ
	auto end = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

	std::cout << "標準new/deleteの処理時間: " << duration.count() << " ミリ秒\n";

	return 0;
}