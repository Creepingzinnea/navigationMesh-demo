#include <stdafx.h>
#include "Player.h"
#include "GameShared.hpp"

void Player::Move(const float aTimeDelta, const Tga::InputManager& aInputManager, const Tga::Vector2f aResolution)
{
	using namespace GameShared;

	sDirections dir;
	Tga::Sprite2DInstanceData& spriteInstance = mySpriteInstance->spriteInstanceData;

	if (aInputManager.IsKeyHeld(static_cast<int>(Key::W)) && aInputManager.IsKeyHeld(static_cast<int>(Key::D)))
	{
		myForward += dir.northEast * myAcceleration;
		spriteInstance.myUV.x = 0;
		spriteInstance.myUV.y = 0;
	}
	else if (aInputManager.IsKeyHeld(static_cast<int>(Key::W)) && aInputManager.IsKeyHeld(static_cast<int>(Key::A)))
	{
		myForward += dir.northWest * myAcceleration;
		spriteInstance.myUV.x = -1;
		spriteInstance.myUV.y = 0;
	}
	else if (aInputManager.IsKeyHeld(static_cast<int>(Key::S)) && aInputManager.IsKeyHeld(static_cast<int>(Key::D)))
	{
		myForward += dir.southEast * myAcceleration;
		spriteInstance.myUV.x = 0;
		spriteInstance.myUV.y = -1;
	}
	else if (aInputManager.IsKeyHeld(static_cast<int>(Key::S)) && aInputManager.IsKeyHeld(static_cast<int>(Key::A)))
	{
		myForward += dir.southWest * myAcceleration;
		spriteInstance.myUV.x = -1;
		spriteInstance.myUV.y = -1;
	}
	else if (aInputManager.IsKeyHeld(static_cast<int>(Key::W)))
	{
		myForward += dir.north * myAcceleration;
		spriteInstance.myUV.y = 0;
	}
	else if (aInputManager.IsKeyHeld(static_cast<int>(Key::D)))
	{
		myForward += dir.east * myAcceleration;
		spriteInstance.myUV.x = 0;
	}
	else if (aInputManager.IsKeyHeld(static_cast<int>(Key::S)))
	{
		myForward += dir.south * myAcceleration;
		spriteInstance.myUV.y = -1;
	}
	else if (aInputManager.IsKeyHeld(static_cast<int>(Key::A)))
	{
		myForward += dir.west * myAcceleration;
		spriteInstance.myUV.x = -1;
	}
	else if (myForward.Length() > 0)
	{
		myForward *= 1.0f - myDeceleration * aTimeDelta;
		if (myForward.LengthSqr() < 0.001f)
		{
			myForward = Tga::Vector2f(0.0f, 0.0f);
		}
	}

	float speed = std::clamp(myForward.Length(), 0.f, myMaxSpeed);
	Tga::Vector2f normalizedVector = myForward.GetNormalized();
	myForward = normalizedVector * speed;

	spriteInstance.myPosition += (myForward * aTimeDelta);
	WrapAround(spriteInstance.myPosition, aResolution);
}

bool Player::HasMoved(float aDistanceTreshold)
{
	float currentDistance = Tga::Vector2f(mySpriteInstance->spriteInstanceData.myPosition - myPreviousPosition).Length();
	myPreviousPosition = mySpriteInstance->spriteInstanceData.myPosition;

	std::cout << "Distance: " << currentDistance << std::endl;

	if (currentDistance > aDistanceTreshold)
	{
		return true;
	}

	return false;
}
