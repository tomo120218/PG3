#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

typedef int (*JudgeFn)(int roll); // 奇数/偶数判定用関数ポインタ
typedef void (*RevealCallback)(int roll, int isCorrect); // 結果表示コールバック関数

int JudgeOdd(int roll) {
    return (roll % 2 == 1);
}

int JudgeEven(int roll) {
    return (roll % 2 == 0);
}

void DelayReveal(RevealCallback callback, unsigned int delayMs, int roll, int isCorrect) {
    Sleep(delayMs);
    callback(roll, isCorrect);
}

void ShowResult(int roll, int isCorrect) {
    if (isCorrect) {
        printf("正解\nサイコロの出目は %d\n", roll);
    } else {
        printf("不正解\nサイコロの出目は %d\n", roll);
    }
}

//=========================
// ユーザー入力を受け取る関数
//=========================
JudgeFn ReadUserPick(void) {
    char input[16];
    printf("サイコロの出目が奇数(odd)か偶数(even)か入力：");
    scanf_s("%s", input, (unsigned)_countof(input));

    if (input[0] == 'o' || input[0] == 'O') {
        return JudgeOdd;
    } else if (input[0] == 'e' || input[0] == 'E') {
        return JudgeEven;
    } else {
        printf("入力が無効です。デフォルトで奇数を選択します。\n");
        return JudgeOdd;
    }
}

//=========================
// メイン関数
//=========================
int main(void) {

    srand((unsigned int)time(NULL));

    // ① ユーザーに奇数/偶数を選ばせる
    JudgeFn judgeFn = ReadUserPick();

    // ② サイコロを振る
    int roll = rand() % 6 + 1;

    // ③ 判定
    int isCorrect = judgeFn(roll);

    // ④ 3秒待って結果を表示
    printf("判定中...\n");
    DelayReveal(ShowResult, 3000, roll, isCorrect);

    return 0;
}