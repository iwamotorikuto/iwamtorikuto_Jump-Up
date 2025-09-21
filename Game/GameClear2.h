#pragma once

class Fade;

class GameClear2 : public IGameObject
{
public:
	GameClear2();
	~GameClear2();
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	Fade* m_fade = nullptr;
	SpriteRender   m_spriteRender;
	SoundSource* m_GameClearBGM2;
	float          m_alpha = 0.0f;           //pressbutton‚Ìƒ¿’lB
	bool           m_isWaitFadeout = false;
};
