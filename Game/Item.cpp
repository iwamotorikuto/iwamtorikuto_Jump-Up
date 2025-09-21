#include "stdafx.h"
#include "Item.h"
#include "Player.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

Item::Item()
{
	//モデルを読み込む。
	m_modelRender.Init("Assets/Item/Item.tkm");

	//プレイヤーのオブジェクトを探して持ってくる。
	player = FindGO<Player>("player");
	
	//大きさの変更
	m_modelRender.SetScale({ 10.0f,10.0f,10.0f });
}

Item::~Item()
{

}

void Item::Update()
{
	Move();

	//プレイヤーからsnowballに向かうベクトルを計算。
	Vector3 diff = player->m_position - m_position;
	//ベクトルの長さが50.0fより小さかったら。
	if (diff.Length() <= 100.0f)
	{
		//カウントを+1する
		player->m_itemCount += 1;

		//自身を削除する
		DeleteGO(this);
	}

	//絵描きさんの更新処理
	m_modelRender.Update();
}

void Item::Move()
{
	m_modelRender.SetPosition(m_position);
}

void Item::Render(RenderContext& rc)
{
	//Itemを描画する。
	m_modelRender.Draw(rc);
}