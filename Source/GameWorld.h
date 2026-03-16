#pragma once
#include "GameShared.hpp"
#include "tge/input/InputManager.h"
#include "tge/graphics/Camera.h"
#include "tge/drawers/SpriteDrawer.h"
#include "Player.h"
#include "Follower.h"
#include <tge/text/text.h>
#include <unordered_map>

class Navmesh;

class GameWorld
{
public:
	GameWorld();
	~GameWorld();

	void Init();
	void Update(float aTimeDelta, Tga::InputManager* anInput);
	void Render();
	
private:
	Player myPlayer;
	Follower myFollower;

	std::vector<Tga::SpriteSharedData> mySpriteSharedDatas;
	std::vector<GameShared::sSpriteInstance> mySpriteInstances;

	Tga::SpriteDrawer mySpriteDrawer;
	Navmesh* myNavmesh;
	Tga::Vector2f myStartPosition;
	Tga::Vector2f myEndPosition;

	Tga::Text myText;
};