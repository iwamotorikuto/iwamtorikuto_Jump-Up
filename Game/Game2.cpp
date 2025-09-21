#include "stdafx.h"
#include "Game2.h"
#include "BackGround2.h"
#include "GameClear2.h"
#include "GameOver2.h"
#include "Player.h"
#include "GameCamera.h"
#include "Item.h"
#include "Title.h"
#include "Fade.h"
#include "GameClear.h"
#include "nature/SkyCube.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"



Game2::Game2()
{
	//プレイヤーのオブジェクトを作る。
	m_player = NewGO<Player>(0, "player");

	//ゲームカメラのオブジェクトを作る。
	m_gameCamera = NewGO<GameCamera>(0, "gamecamera");

	//背景のオブジェクトを作る。
	m_backGround2 = NewGO<BackGround2>(0);

	Item* item2 = NewGO<Item>(0, "item");
	item2->m_position = { -30.0f,1600.0f, 25.0f };
	item2->firstPosition = item2->m_position;


	//ゲーム中のBGMを読み込む。
	g_soundEngine->ResistWaveFileBank(2, "Assets/Sound/Game.wav");

	//ゲーム中のBGMを再生する。
	m_gameBGM = NewGO<SoundSource>(0);
	m_gameBGM->Init(2);
	m_gameBGM->Play(true);
}

Game2::~Game2()
{
	//プレイヤーを削除する。
	DeleteGO(m_player);
	//ゲームカメラを削除する。
	DeleteGO(m_gameCamera);
	//ゲーム中のBGMを削除する。
	DeleteGO(m_gameBGM);
	//背景を削除する。
	DeleteGO(m_backGround2);

	DeleteGO(m_skyCube);
}

bool Game2::Start()
{
	//現在の空を破棄
	DeleteGO(m_skyCube);
	//空もオブジェクトを作成する。
	m_skyCube = NewGO<SkyCube>(0, "skyCube");

	m_skyCube->SetLuminance(1.0f);
	m_skyCube->SetType((EnSkyCubeType)m_skyCubeType);

	//環境の計算のためのILBテクスチャをセットする。
	g_renderingEngine->SetAmbientByIBLTexture(m_skyCube->GetTextureFilePath(), 1.0f);
	//環境日光の影響が分かりやすいように、ディレクションライトはオフに。
	g_renderingEngine->SetDirectionLight(0, g_vec3Zero, g_vec3Zero);
	
	m_fade = FindGO<Fade>("fade");
	if (m_fade == nullptr) {
		m_fade = NewGO<Fade>(0, "fade");
	}
	m_fade->StartFadeIn();
	return true;
}

void Game2::NotifyGameClear()
{
	m_isWaitFadeout = true;
	m_fade->StartFadeOut();
}

void Game2::NotifyGameOver()
{
	m_isWaitFadeout = true;
	m_fade->StartFadeOut();
}

void Game2::Update()
{
	if (m_isWaitFadeout) {
		if (!m_fade->IsFade()) {
			NewGO<GameClear>(0, "gameclear");
			DeleteGO(this);
		}
	}

	//制限時間の表示
	wchar_t Timertext[256];
	//桁数の指定
	swprintf_s(Timertext, 256, L"%4.2f秒", (float)Timer);

	m_fontRender.SetText(Timertext);
	m_fontRender.SetPosition({ 735.0f,450.0f,0.0f });

	//制限時間
//ゲームオーバー
	Timer -= g_gameTime->GetFrameDeltaTime();
	if (Timer <= 1.0f) {
		NewGO<GameOver2>(0, "gameover2");
		DeleteGO(this);
	}
}

void Game2::Render(RenderContext&  rc)
{
	m_fontRender.Draw(rc);

	//ゲームクリア
	if (m_player->m_itemCount >= 1)
	{
		NewGO<GameClear2>(0, "gameclear2");
		DeleteGO(this);
	}
}
