#include <cstdio>

using namespace std;

// 乗り物クラス（基底クラス）
class Vehicle {
public:
    virtual void move() const = 0; // 純粋仮想関数
};

// 車クラス（派生クラス）
class Car : public Vehicle {
public:
    void move() const override {
        printf("車は道路を走る\n");
    }
};

// 飛行機クラス（派生クラス）
class Airplane : public Vehicle {
public:
    void move() const override {
        printf("飛行機は空を飛ぶ\n");
    }
};

int main() {
    Vehicle* vehicle1 = new Car();
    Vehicle* vehicle2 = new Airplane();

    vehicle1->move();
    vehicle2->move();

    delete vehicle1;
    delete vehicle2;

    return 0;
}
