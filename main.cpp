#include <stdio.h>

int Recursive(int kyuuryou, int zikan, int kotei) {

    printf("時間:%d　給料:%d円　固定給:%d円\n", zikan, kyuuryou, kotei);

    // 給料が1万を超えたら表示
    if (kyuuryou >= 10000) {
        printf("★給料が1万を超えた！(%d円)\n", kyuuryou);
    }

    // 給料更新
    kyuuryou = kyuuryou * 2 - 50;
    // 固定給も増える
    kotei += 1072;

    // 給料が固定給を超えたら終了
    if (kyuuryou >= kotei) {
        printf("時間:%d　給料:%d円　固定給:%d円\n", zikan + 1, kyuuryou, kotei);
        printf("★%d時間後に超える！\n", zikan + 1);
        return zikan + 1;
    }

    // 再帰呼び出し
    return Recursive(kyuuryou, zikan + 1, kotei);
}

int main() {

    int saiki = 100;   // 初期給料
    int ippan = 1226;  // 初期固定給
    int zikan = 0;

    int result1 = Recursive(saiki, zikan, ippan);

    return 0;
}