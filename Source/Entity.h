#pragma once
#include <tge/sprite/sprite.h>
#include "GameShared.hpp"

class Entity
{
public:
	Entity() = default;
	~Entity();

	void Init(Tga::Vector2f aPosition, Tga::SpriteSharedData aSprite, GameShared::sSpriteInstance* aSpriteInstance);
	inline const Tga::Vector2f& GetPosition() { return mySpriteInstance->spriteInstanceData.myPosition; };

protected: 
	GameShared::sSpriteInstance* mySpriteInstance = {};
};