#include "stdafx.h"
#include "BackGround2.h"

BackGround2::BackGround2()
{
	m_modelRender.Init("Assets/modelData/Map/Map2.tkm");
	//m_modelRender.Update();
	m_physicsStaticObject.CreateFromModel(m_modelRender.GetModel(),
		m_modelRender.GetModel().GetWorldMatrix());
}

BackGround2::~BackGround2()
{

}

void BackGround2::Render(RenderContext& rc)
{
	//ƒ‚ƒfƒ‹‚ğ•`‰æ‚·‚éB
	m_modelRender.Draw(rc);
}