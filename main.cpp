#include "Novice.h"
#include <thread>
#include <vector>
#include <fstream>
#include <sstream>
#include <mutex>
#include <atomic>

static const char kWindowTitle[] = "CSV MapChip Thread Sample";

//==============================
// グローバル変数
//==============================
std::vector<std::vector<int>> mapData;
std::mutex mapMutex;
std::atomic<bool> isLoaded = false;

//==============================
// CSV読み込み（別スレッド）
//==============================
void LoadCSVMap(const char* filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return;
    }

    std::vector<std::vector<int>> tempMap;
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string value;
        std::vector<int> row;

        while (std::getline(ss, value, ',')) {
            row.push_back(std::stoi(value));
        }
        tempMap.push_back(row);
    }

    // 排他制御して共有データへコピー
    {
        std::lock_guard<std::mutex> lock(mapMutex);
        mapData = tempMap;
    }

    isLoaded = true;
}

//==============================
// エントリーポイント
//==============================
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

    Novice::Initialize(kWindowTitle, 1280, 720);

    // CSV読み込みを別スレッドで開始
    std::thread loadThread(LoadCSVMap, "map.csv");

    while (Novice::ProcessMessage() == 0) {
        Novice::BeginFrame();

        // マップ描画
        if (isLoaded) {
            std::lock_guard<std::mutex> lock(mapMutex);

            const int chipSize = 32;

            for (int y = 0; y < mapData.size(); y++) {
                for (int x = 0; x < mapData[y].size(); x++) {
                    int chip = mapData[y][x];

                    if (chip == 1) {
                        Novice::DrawBox(
                            x * chipSize,
                            y * chipSize,
                            chipSize,
                            chipSize,
                            0.0f,
                            RED,
                            kFillModeSolid
                        );
                    } else if (chip == 2) {
                        Novice::DrawBox(
                            x * chipSize,
                            y * chipSize,
                            chipSize,
                            chipSize,
                            0.0f,
                            BLUE,
                            kFillModeSolid
                        );
                    }
                }
            }
        } else {
            //Novice::ScreenPrintf(20, 20, "Loading map...");
        }

        Novice::EndFrame();
    }

    // スレッド終了待ち
    loadThread.join();

    Novice::Finalize();
    return 0;
}