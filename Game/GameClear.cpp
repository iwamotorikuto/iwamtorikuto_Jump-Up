#include "stdafx.h"
#include "GameClear.h"
#include "Player.h"
#include "Game.h"
#include "Title.h"
#include "Item.h"
#include "Fade.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"
#include "Game2.h"

GameClear::GameClear()
{
	
}

GameClear::~GameClear()
{
	DeleteGO(m_GameClearBGM);
}

bool GameClear::Start()
{
	m_spriteRender.Init("Assets/GameClear/GameClear.DDS", 1920.0f, 1080.0f);

	//BGM
	g_soundEngine->ResistWaveFileBank(3, "Assets/Sound/GameClear.wav");
	m_GameClearBGM = NewGO<SoundSource>(0);
	m_GameClearBGM->Init(3);
	m_GameClearBGM->Play(false);
	//効果音
	g_soundEngine->ResistWaveFileBank(4, "Assets/Sound/GameClear2.wav");


	m_fade = FindGO<Fade>("fade");
	if (m_fade == nullptr)
	{
		m_fade = NewGO<Fade>(0, "fade");
	}
	m_fade->StartFadeIn();

	return true;
}

void GameClear::Update()
{
	
	if (g_pad[0]->IsTrigger(enButtonB))
	{
		//効果音の再生
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(4);
		se->SetVolume(3.5f);
		se->Play(false);
		NewGO<Game2>(0);
		DeleteGO(this);
	}

	//α値を変更させる。
	if (m_isWaitFadeout)
	{
		m_alpha += g_gameTime->GetFrameDeltaTime() * 20.5f;
	}
	else
	{
		m_alpha += g_gameTime->GetFrameDeltaTime() * 1.2f;
	}

	//画像の更新。
	m_spriteRender.Update();
}

void GameClear::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
}