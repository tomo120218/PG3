#include <stdio.h>

int Recursive(int kyuuryou, int zikan, int kotei) {
    if (kyuuryou >= kotei) {
        printf("%d時間後に超える\n", zikan);
        return zikan;
    }

    printf("時間:%d　給料:%d　固定給:%d\n", zikan, kyuuryou, kotei);

    kyuuryou = kyuuryou * 2 - 50;   // 次の時間の給料計算
    return Recursive(kyuuryou, ++zikan, kotei);  // 時間を進めて再帰呼び出し
}

int main() {

    int saiki = 100;   // 再帰的な給料の初期値
    int ippan = 1226;  // 一般的な固定給
    int zikan = 0;     // 経過時間
    int result1 = Recursive(saiki, zikan, ippan);

    return 0;
}