#include "stdafx.h"
#include "GameWorld.h"
#include <tge/graphics/GraphicsEngine.h>
#include <tge/drawers/SpriteDrawer.h>
#include <tge/texture/TextureManager.h>
#include "tge/input/InputManager.h"
#include "navmesh.h"
#include "Palette.hpp"


GameWorld::GameWorld()
	: myNavmesh(nullptr), myStartPosition(0.f, 0.f), myEndPosition(0.f, 0.f)
{
}

GameWorld::~GameWorld()
{
	delete myNavmesh;
}

void GameWorld::Init()
{
	const auto& engine = *Tga::Engine::GetInstance();

	myNavmesh = new Navmesh();
	myNavmesh->Init("navmesh/navmesh.obj");
	mySpriteDrawer.Init();

	//Init sprite shared datas
	mySpriteInstances.reserve(2);

	Tga::SpriteSharedData insect;
	insect.myTexture = engine.GetTextureManager().GetTexture(L"../EngineAssets/Sprites/Insect0.dds");
	mySpriteSharedDatas.push_back(insect);	//#1
	Tga::SpriteSharedData insect0;
	insect0.myTexture = engine.GetTextureManager().GetTexture(L"../EngineAssets/Sprites/Insect1.dds");
	mySpriteSharedDatas.push_back(insect0);	//#1

	//Init entities
	//player
	GameShared::sSpriteInstance& instancePtr = mySpriteInstances.emplace_back();
	myPlayer.Init({ 50,50 }, mySpriteSharedDatas[0], &instancePtr);
	//follower
	GameShared::sSpriteInstance& instancePtr0 = mySpriteInstances.emplace_back();
	myFollower.Init({ 400,400 }, mySpriteSharedDatas[1], &instancePtr0);

	myText.SetText("Navigation mesh and Follower AI Demo!     Controls: WASD - Move the butterfly");

	Tga::Vector2f res = static_cast<Tga::Vector2f>(engine.GetWindowSize());
	Tga::Vector2f offset = { 0.01f, 0.94f };
	myText.SetPosition(res * offset);

	myText.SetScale(1.0f);

}

void GameWorld::Update(float aTimeDelta, Tga::InputManager* anInput)
{
	const auto& engine = *Tga::Engine::GetInstance();
	Tga::Vector2f windowSize = static_cast<Tga::Vector2f>(engine.GetWindowSize());

	myPlayer.Move(aTimeDelta, *anInput, windowSize);
	myFollower.Update(aTimeDelta, myPlayer.GetPosition(), *myNavmesh);
}

void GameWorld::Render()
{
	const auto& engine = *Tga::Engine::GetInstance();
	Tga::DebugDrawer& debugDrawer = engine.GetDebugDrawer();

	myNavmesh->RenderNavmesh(debugDrawer);
	myNavmesh->RenderConnections(debugDrawer);
	myFollower.RenderPath(debugDrawer);

	if (myStartPosition.Length() != 0)
	{
		debugDrawer.DrawCircle({ myStartPosition.myX, myStartPosition.myY }, 5.0f, Palette::SlateGray);
	}

	if (myEndPosition.Length() != 0)
	{
		debugDrawer.DrawCircle({ myEndPosition.myX, myEndPosition.myY }, 5.0f, Palette::SlateGray);
	}

	for (auto it = mySpriteInstances.begin(); it != mySpriteInstances.end(); )
	{
		mySpriteDrawer.Draw(mySpriteSharedDatas[it->spriteSharedId], it->spriteInstanceData);

		if (it->markedForDestroy) it = mySpriteInstances.erase(it);
		else ++it;
	}

	myText.Render();
}


