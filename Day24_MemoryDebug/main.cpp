// ▼ デバッグ用に3行を追加（順番も重要）
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

#include <iostream>
#include "LinearAllocator_NG.h" // ← NGファイルを使用
#include "BenchmarkSoA.h"

/*
 * =========================================================
 * Day 24: メモリリーク監視システムの導入と意図的検知テスト
 *
 * 概要:
 * 本プロジェクトは、Day 23で構築した基盤モジュールに対し、
 * メモリリークを1バイトの漏れもなく監視するCRTデバッグ機能を組み込んだ
 * 安全性実証用のテスト環境（NGテスト）である。
 *
 * 意図的に解放処理を外した「LinearAllocator_NG.h」を使用し、
 * 監視システムが未解放のヒープ領域を確実に検知・報告できるかを証明する。
 * =========================================================
 */

void DemoAllocator() {
    std::cout << "\n=== 1. カスタムアロケータ デモ ===\n";

    // システム起動時に巨大なメモリを1回だけ確保
    LinearAllocator enginePool(10000);
    std::cout << "容量 " << enginePool.getCapacity() << " のメモリプールを確保しました。\n";

    // OSに頼らず、独自にアドレスを切り出してゲーム側へ渡す
    float* playerCoords = enginePool.allocate(3);
    playerCoords[0] = 10.0f;
    playerCoords[1] = 20.5f;
    playerCoords[2] = 30.0f;

    std::cout << "プールから3要素分のアドレスを即座に割り当てました。\n";
    std::cout << "使用量: " << enginePool.getUsed() << " / " << enginePool.getCapacity() << "\n";
}

void DemoBenchmark() {
    std::cout << "\n=== 2. データ指向設計(SoA) ベンチマーク ===\n";
    BenchmarkSoA::RunBenchmark();
}

int main() {
    // ▼ Day23のmain関数の「一番最初」にこの1行を追加
    // プログラム終了時に自動でメモリリークを検出し、Visual Studioの「出力」ウィンドウに報告する設定
    //あえてメモリを解放し忘れた状態を作り挙動を確認
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    std::cout << "#############################################\n";
    std::cout << " 統合アーキテクチャ 検証システム起動\n";
    std::cout << "#############################################\n";

    DemoAllocator();
    DemoBenchmark();

    std::cout << "\n全デモンストレーションを終了します。\n";
    return 0;
}