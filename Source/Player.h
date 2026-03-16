#pragma once
#include <tge/input/InputManager.h>
#include "Entity.h"

class Player : public Entity
{
public:
	void Move(const float aTimeDelta, const Tga::InputManager& aInputManager, const Tga::Vector2f aResolution);
	bool HasMoved(float aDistanceTreshold);

private:
	
	Tga::Vector2f myForward;
	Tga::Vector2f myPreviousPosition = {};
	float myAcceleration = 13.75f;
	float myDeceleration = 2.75f;
	float myMaxSpeed = 780.0f;
};