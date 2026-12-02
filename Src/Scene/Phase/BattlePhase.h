#pragma once
#include <memory>
#include <string>
#include "../../Manager/InputManager.h"
#include"../../Object/ActionGauge.h"
#include "PhaseBase.h"

class GameScene;
class Player;
class Enemy;

class BattlePhase : public PhaseBase
{
public:

	enum BATTLE_PHASE
	{
		COMMAND_SELECT,	//コマンド選択
		PLAYER_TURN,	//プレイヤーのターン
		ENEMY_TURN,		//敵のターン
		BATTLE_END,		//戦闘終了
	};

	enum COMMAND_TYPE
	{
		ATTACK,			//攻撃
		TALK,			//話す
		RUN,			//逃げる
		MAX				//最大値
	};

	//攻撃フェーズの中の細かいステップ
	enum class AttackStep {
		MOVING_GAUGE,     //バーを動かして止める段階
		WAIT_FOR_MESSAGE  //止めた後のメッセージ確認（決定待ち）段階
	};

	//話すフェーズの中の細かいステップ
	enum class TalkStep {
		SELECT_TALK,     //はなすを実行してセリフをセットする段階
		WAIT_FOR_MESSAGE //表示されたセリフを確認して、次へ進む段階
	};

	static constexpr int RUN_SUCCESS_RATE = 0;	//逃げれる確率(%)

	static constexpr int MAX_COMMANDS = 3;		//コマンドの最大数

	static constexpr int ARROW_POS_X = 275;		//矢印座標X
	static constexpr int ARROW_POS_Y = 628;		//矢印座標Y
	static constexpr int ARROW_OFFSET = 225;	//矢印のオフセット

	const float COMBO_BONUS = 0.2f;				//コンボ成功時の倍率上昇値
	const float MAX_COMBO = 2.0f;				//コンボの最大倍率

	static constexpr int EFFECT_NUM = 5;		//画像の分割総数
	static constexpr int NUM_X = 5;				//X方向の分割数
	static constexpr int NUM_Y = 1;				//Y方向の分割数

	static constexpr int EFFECT_WIDTH = 240;	//攻撃エフェクトの幅
	static constexpr int EFFECT_HEIGHT = 240;	//攻撃エフェクトの高さ

	static constexpr float EFFECT_SPEED = 0.2f;	//攻撃エフェクトのアニメーション速度

	static constexpr int EFFECT_POS_X = 500;	//攻撃エフェクトの表示位置X
	static constexpr int EFFECT_POS_Y = 100;	//攻撃エフェクトの表示位置Y

	BattlePhase(GameScene& gameScene);
	~BattlePhase();
	void Init(void)override;
	void Update(void)override;
	void Draw(void)override;
	void Release(void)override;
private:

	InputManager& ins_ = InputManager::GetInstance();

	GameScene& gameScene_;			//親の情報を渡す
	std::unique_ptr<Player> player_;	//プレイヤーの情報を渡す
	std::unique_ptr<Enemy> enemy_;		//敵の情報を渡す
	ActionGauge actionGauge_;		//アクションゲージ

	std::string currentMessage_; // 現在表示するメッセージ

	BATTLE_PHASE battlePhase_;		//バトルフェーズの種類
	COMMAND_TYPE commandType_;		//コマンドの種類

	AttackStep attackStep_ = AttackStep::MOVING_GAUGE;	//攻撃フェーズの中の細かいステップ
	TalkStep talkStep_ = TalkStep::SELECT_TALK;			//話すフェーズの中の細かいステップ

	float deltaTime_ = SceneManager::GetInstance().GetDeltaTime();

	bool isBarActive_ = false;		//アクションゲージが動いているかどうか

	bool usedEnemies_[7];			//出現済みの敵を管理

	int battleTurnCnt_;				//バトルのターン数をカウント
	int talkSuccessCount_ = 0;		//現在の説得成功回数

	int damageCount_ = 0;			// ダメージを受けた回数
	bool isHalfHpTalkDone_ = false; // HP半分時のセリフを再生済みか

	int comboCount_ = 0;            //連続成功回数

	float damageFlashTimer_ = 0.0f;	//被ダメージ時の画面フラッシュ

	const float DAMAGE_FLASH_DURATION = 0.15f;
	const int DAMAGE_FLASH_MAX_ALPHA = 100;

	void SpawnEnemy();				// 敵の初期化処理

	int selectedIndex_ = 0;			//選択中のコマンドのインデックス

	int battleImage_;				//背景画像

	int cursorImage_;				//カーソル画像
	int attackImage_;				//攻撃画像
	int talkImage_;					//会話画像
	int escapeImage_;				//逃走画像

	const float ATTACK_EFFECT_DURATION = 0.36f;

	int attackEffect_[5];			//攻撃エフェクト画像
	float stepAnim_ = 0.0f;			//攻撃エフェクトのアニメーション用のステップ
	int effectIndex_ = 0;			//攻撃エフェクトのインデックス
	float effectTimer_ = 0;			//攻撃エフェクトのタイマー
	bool isHit_ = false;			//攻撃がヒットしたかどうか

	void UpdateCommandSelect(void);	//コマンド選択の更新処理
	void UpdatePlayerTurn(void);	//プレイヤーのターンの更新処理
	void UpdateEnemyTurn(void);		//敵のターンの更新処理
	void UpdateBattleEnd(void);		//戦闘終了の更新処理

	void DrawCommandSelect(void);	//コマンド選択の描画処理
	void DrawPlayerTurn(void);		//プレイヤーのターンの描画処理
	void DrawEnemyTurn(void);		//敵のターンの描画処理
	
	// 改行描画用のヘルパー関数
	void DrawMultilineText(int x, int y, const std::string& text, unsigned int color, int lineHeight);
	
	void ProsesSelectAttack(void);	//攻撃コマンドの処理
	void ProsesSelectTalk(void);	//話すコマンドの処理
	void ProsesSelectRun(void);		//逃げるコマンドの処理

	void ProcessAttackGaugeInput(void); // バーの移動と停止・ダメージ処理
	void ProcessAttackMessageWait(void); // メッセージ確認後のターン移行処理

	void ProcessTalkExecution(void);  // セリフを決定して表示する
	void ProcessTalkMessageWait(void); // セリフ確認後に敵のターンへ移行する

	void DamageTalk(void);	//ダメージを受けたときのセリフ処理

	float GetComboMultiplier() const; //連続成功時の倍率を取得する
};