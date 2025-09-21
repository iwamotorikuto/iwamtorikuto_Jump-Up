#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include "Fade.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

Title::Title()
{
	
}

Title::~Title()
{
	DeleteGO(m_TitleBGM);

}

bool Title::Start()
{
	//画像を読み込む。
	m_spriteRender.Init("Assets/Title/Title.DDS", 1920.0f, 1080.0f);

	//タイトルのBGMを読み込む。
	g_soundEngine->ResistWaveFileBank(11, "Assets/Sound/Title.wav");

	//タイトルのBGMを再生する。
	m_TitleBGM = NewGO<SoundSource>(0);
	m_TitleBGM->Init(11);
	m_TitleBGM->SetVolume(2.5f);
	m_TitleBGM->Play(true);

	//効果音
	g_soundEngine->ResistWaveFileBank(8, "Assets/Sound/GameStart.wav");

	m_fade = FindGO<Fade>("fade");
	if (m_fade == nullptr) 
	{
		m_fade = NewGO<Fade>(0, "fade");
	}
	m_fade->StartFadeIn();

	return true;
}

void Title::Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		//効果音の再生
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(8);
		se->SetVolume(3.5f);
		se->Play(false);
		NewGO<Game>(0);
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

void Title::Render(RenderContext& rc)
{
	//画像を描画する。
	m_spriteRender.Draw(rc);
}
