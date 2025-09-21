#include "stdafx.h"
#include "GameOver.h"
#include "Game.h"
#include "Title.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

GameOver::GameOver() 
{
	//‰æ‘œˆ—
	m_spriteRender.Init("Assets/GameOver/GameOver.DDS", 1920.0f, 1080.0f);

	//BGM
	g_soundEngine->ResistWaveFileBank(5, "Assets/Sound/GameOver.wav");
	m_gameoverBGM = NewGO<SoundSource>(0);
	m_gameoverBGM->Init(5);
	m_gameoverBGM->Play(false);

	//Œø‰Ê‰¹
	g_soundEngine->ResistWaveFileBank(6, "Assets/Sound/GameOver2.wav");

	g_soundEngine->ResistWaveFileBank(7, "Assets/Sound/GameOver3.wav");
}

GameOver::~GameOver() 
{
	DeleteGO(m_gameoverBGM);
}

void GameOver::Update() 
{
	if (g_pad[0]->IsTrigger(enButtonB))
	{
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(6);
		se->Play(false);
		se->SetVolume(3.5f);
		NewGO<Title>(0);
		DeleteGO(this);
	}

	if (g_pad[0]->IsTrigger(enButtonA))
	{
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(7);
		se->Play(false);
		se->SetVolume(3.5f);
		NewGO<Game>(0);
		DeleteGO(this);
	}
}

void GameOver::Render(RenderContext& rc)
{
	//•`‰æˆ—
	m_spriteRender.Draw(rc);
}
