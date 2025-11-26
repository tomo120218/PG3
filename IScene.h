#pragma once

// シーン名
enum SCENE { TITLE, STAGE, CLEAR };

// インターフェースクラス
class IScene {

protected:
	// 現在のシーン番号
	static int sceneNo;

public:
	virtual ~IScene();

	// 初期化
	virtual void Initialize() = 0;

	// 更新
	virtual void Update(char* keys, char* preKeys) = 0;

	// 描画
	virtual void Draw() = 0;

	// 現在のシーン番号を返す
	int GetSceneNo() { return sceneNo; }
};