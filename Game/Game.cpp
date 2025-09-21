#include "stdafx.h"
#include "Game.h"
#include "nature/SkyCube.h"
#include "Player.h"
#include "BackGround.h"
#include "GameCamera.h"
#include "Title.h"
#include "Fade.h"
#include "GameOver.h"
#include "GameClear.h"
#include "Item.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

Game::Game()
{
	m_player = NewGO<Player>(0, "player");

	m_gameCamera = NewGO<GameCamera>(0, "gameCamera");

	m_backGround = NewGO<BackGround>(0);

	Item* item1 = NewGO<Item>(0, "item");
	item1->m_position = { -30.0f,2700.0f, 30.0f };
	item1->firstPosition = item1->m_position;

	//ゲーム中のBGMを読み込む。
	g_soundEngine->ResistWaveFileBank(2, "Assets/Sound/Game.wav");

	//ゲーム中のBGMを再生する。
	m_gameBGM = NewGO<SoundSource>(0);
	m_gameBGM->Init(2);
	m_gameBGM->Play(true);

}

Game::~Game()
{
	DeleteGO(m_player);

	DeleteGO(m_gameCamera);

	DeleteGO(m_backGround);

	DeleteGO(m_gameBGM);

	DeleteGO(m_skyCube);
}

bool Game::Start()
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

void Game::NotifyGameClear()
{
	m_isWaitFadeout = true;
	m_fade->StartFadeOut();
}

void Game::NotifyGameOver()
{
	m_isWaitFadeout = true;
	m_fade->StartFadeOut();
}

void Game::Update()
{
	if(m_isWaitFadeout){
		if (!m_fade->IsFade()) {
			NewGO<Title>(0, "title");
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
		NewGO<GameOver>(0, "gameover");
		DeleteGO(this);
	}
}

void Game::Render(RenderContext& rc)
{
	m_fontRender.Draw(rc);

	//ゲームクリア
	if (m_player->m_itemCount >= 1)
	{
		NewGO<GameClear>(0, "gameclear");
		DeleteGO(this);
	}
}

