#pragma once

class Fade;

class GameClear : public IGameObject
{
public:
	GameClear();
	~GameClear();
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	Fade*          m_fade = nullptr;
	SpriteRender   m_spriteRender;
	SoundSource*   m_GameClearBGM;
	float          m_alpha = 0.0f;           //pressbutton‚Ìƒ¿’lB
	bool           m_isWaitFadeout = false;
};

