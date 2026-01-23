#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <thread>

std::vector<std::vector<int>> mapData;

// CSV読み込み（別スレッド）
void LoadCSV() {
    std::ifstream file("map.csv");
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::vector<int> row;
        std::string value;

        while (std::getline(ss, value, ',')) {
            row.push_back(std::stoi(value));
        }
        mapData.push_back(row);
    }
}

int main() {

    // CSV読み込みを並列で実行
    std::thread loadThread(LoadCSV);
    loadThread.join(); // 読み込み完了待ち

    // 黒画面にマップ表示
    for (auto& row : mapData) {
        for (int chip : row) {
            if (chip == 0) {
                std::cout << "  ";
            } else if (chip == 1) {
                std::cout << "○ ";
            } else if (chip == 2) {
                std::cout << "× ";
            }
        }
        std::cout << "\n";
    }

    return 0;
}