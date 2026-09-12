
#include <iostream>
#include <memory>
#include <windows.h> // 必須

int main()
{
    // 実行画面をUTF-8モードに強制する
    SetConsoleOutputCP(CP_UTF8);

    {
        std::cout << "--- ブロックに入りました ---" << std::endl;

        std::unique_ptr<int> smartPtr(new int(200));

        std::cout << "スマートポインタが確保したアドレス : " << smartPtr.get() << std::endl;
        std::cout << "中身の値 : " << *smartPtr << std::endl;
        std::cout << "--- ブロックを抜けます ---" << std::endl;
    }

    std::cout << "メモリは自動で安全に解放されました。" << std::endl;
    return 0;
}