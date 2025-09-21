#pragma once

class Player;
class GameCamera;
class BackGround;
class Fade;
class Item;

class Game : public IGameObject
{
public:
	Game();
	~Game();
	bool Start();
	void Update();
	void NotifyGameClear();
	void NotifyGameOver();
	void Render(RenderContext& rc);
private:
	Player*               m_player = nullptr;
	BackGround*           m_backGround = nullptr;
	ModelRender           m_modelRender;
	GameCamera*           m_gameCamera = nullptr;
	Vector3*              m_position;
	SkyCube*              m_skyCube = nullptr;
	Fade*                 m_fade = nullptr;
	Item*                 m_item;
	SoundSource*          m_gameBGM;
	bool                  m_isWaitFadeout = false;
	int                   m_skyCubeType = enSkyCubeType_Day;
	//テキスト表示
	FontRender            m_fontRender;
	float                 Timer = 80.0f;
    float                 m_timer;
};

