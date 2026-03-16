#pragma once
#include <tge/input/InputManager.h>
#include <tge/drawers/DebugDrawer.h>
#include <vector>
#include "Entity.h"
#include "navmesh.h"

class Follower : public Entity
{
public:
	void Update(const float aTimeDelta, Tga::Vector2f aGoalPosition, Navmesh& aNavMesh);
	void SetNextWaypoint();
	void RenderPath(Tga::DebugDrawer& aDebugDrawer);

private:
	std::vector<Tga::Vector2f> myPath;
	Tga::Vector2f myForward;
	int myCurrentWaypoint = 0;
	float mySpeed = 400.0f;
	float myPathfindingTimer = 0.0f;
	float myPathfindingCooldown = 0.3f;
};