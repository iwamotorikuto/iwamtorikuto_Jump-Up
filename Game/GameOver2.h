#pragma once

class explain;

class GameOver2 :public IGameObject
{
public:
	GameOver2();
	~GameOver2();
	void Update();
	void Render(RenderContext& rc);

	SpriteRender m_spriteRender;
	SoundSource* m_gameoverBGM2;
};
