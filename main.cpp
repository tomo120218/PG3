#include <iostream>
using namespace std;

class Enemy {
public:
    void Update();   // 状態の更新
    void Approach(); // 接近
    void Attack();   // 射撃
    void Retreat();  // 離脱

    // 関数ポインタテーブル
    static void (Enemy::* table[])();

private:
    int index = 0; // 現在の状態インデックス
};

// ===== 各状態の処理 =====

// 接近状態
void Enemy::Approach() {
    cout << "敵が接近！" << endl;
}

// 射撃状態
void Enemy::Attack() {
    cout << "敵が射撃！" << endl;
}

// 離脱状態
void Enemy::Retreat() {
    cout << "敵が離脱！" << endl;
}

// ===== 更新関数 =====
void Enemy::Update() {
    // 現在の状態関数を実行
    (this->*table[index])();

    cout << "次の状態に移行 (0: はい、他: いいえ)";
    int input;
    cin >> input;

    // 入力が0なら次の状態へ
    if (input == 0) {
        index = (index + 1) % 3; // 0→1→2→0 と循環
    }
    cout << "-----------------------------------" << endl;
}

// ===== メンバ関数ポインタテーブル =====
void (Enemy::* Enemy::table[])() = {
    &Enemy::Approach, // 0
    &Enemy::Attack,   // 1
    &Enemy::Retreat   // 2
};

// ===== メイン関数 =====
int main() {

    Enemy enemy;

    while (1) {
        enemy.Update();
    }

    return 0;
}