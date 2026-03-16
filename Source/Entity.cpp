#include <stdafx.h>
#include "Entity.h"
#include <tge/texture/TextureManager.h>

Entity::~Entity()
{
	mySpriteInstance->markedForDestroy = true;
}

void Entity::Init(Tga::Vector2f aPosition, Tga::SpriteSharedData aSprite, GameShared::sSpriteInstance* aSpriteInstance)
{
	Tga::Engine* engine = Tga::Engine::GetInstance();
	Tga::Vector2f resolution = static_cast<Tga::Vector2f>(engine->GetRenderSize());

	mySpriteInstance = aSpriteInstance;
	mySpriteInstance->spriteSharedId = GameShared::ourSpriteSharedDataIds++;
	mySpriteInstance->spriteInstanceData.myPosition = aPosition;
	mySpriteInstance->spriteInstanceData.mySize = aSprite.myTexture->CalculateTextureSize();
}

