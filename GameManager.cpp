#include "GameManager.h"
#include "IScene.h"
#include "TitleScene.h"
#include "StageScene.h"
#include "ClearScene.h"
#include "Novice.h"
#include <cstring>

GameManager::GameManager() {

	// シーン生成
	sceneArr_[TITLE] = std::make_unique<TitleScene>();
	sceneArr_[STAGE] = std::make_unique<StageScene>();
	sceneArr_[CLEAR] = std::make_unique<ClearScene>();

	// 初期シーンはタイトル
	currentSceneNo_ = TITLE;
	prevSceneNo_ = currentSceneNo_;
}

GameManager::~GameManager() {}

int GameManager::Run() {

	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	while (Novice::ProcessMessage() == 0) {

		Novice::BeginFrame();

		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		// 前のシーン番号を保存
		prevSceneNo_ = currentSceneNo_;

		// 現在のシーン番号を取得
		currentSceneNo_ = sceneArr_[currentSceneNo_]->GetSceneNo();

		// シーンが変わったら初期化
		if (prevSceneNo_ != currentSceneNo_) {
			sceneArr_[currentSceneNo_]->Initialize();
		}

		// 更新
		sceneArr_[currentSceneNo_]->Update(keys, preKeys);

		// 描画
		sceneArr_[currentSceneNo_]->Draw();

		Novice::EndFrame();

		// ESCで終了
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	return 0;
}