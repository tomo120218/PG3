#include <stdio.h>
#include "IShape.h"
#include "Circle.h"
#include "Rectangle.h"

int main(void) {

    IShape* shape[2];

    shape[0] = new Circle;
    shape[1] = new Rectangle;

    printf("円の半径:4\n短形の底辺:2\n短形の高さ:3\n");

    // 面積計算
    for (int i = 0; i < 2; i++) {
        shape[i]->Size();
    }

    printf("\n");

    // 面積表示
    for (int i = 0; i < 2; i++) {
        shape[i]->Draw();
    }

    // メモリ解放
    delete shape[0];
    delete shape[1];

    return 0;
}