#pragma once

class Player;
class GameCamera;
class BackGround2;
class Item;
class Fade;

class Game2 : public IGameObject
{
public:
	Game2();
	~Game2();
	bool Start();
	void Update();
	void NotifyGameClear();
	void NotifyGameOver();
	void Render(RenderContext& rc);

	Player*         m_player;
	GameCamera*     m_gameCamera;
	BackGround2*     m_backGround2;
	Item*           m_item;
	SkyCube*        m_skyCube = nullptr;
	Vector3         Position;
	SoundSource*    m_gameBGM;
	Fade*           m_fade = nullptr;
	FontRender      m_fontRender;
	int             m_skyCubeType = enSkyCubeType_Day;
	bool            m_isWaitFadeout = false;
	float           Timer =   30.0f;
	float           m_timer;
};

