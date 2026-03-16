#include "stdafx.h"
#include "Follower.h"
#include "navmesh.h"
#include "Palette.hpp"

void Follower::Update(const float aTimeDelta, Tga::Vector2f aGoalPosition, Navmesh& aNavMesh)
{
	myPathfindingTimer += aTimeDelta;

	if (myPathfindingTimer >= myPathfindingCooldown)
	{
		myPathfindingTimer = 0.0f;

		int startIndex = aNavMesh.GetNodeIndex(GetPosition());
		if (startIndex == -1)
		{
			startIndex = aNavMesh.GetNearestNodeIndex(GetPosition());
		}

		auto path = aNavMesh.CalculatePath(startIndex, aNavMesh.GetNodeIndex(aGoalPosition));

		if (!path.empty() && !(path.size() < 2))
		{
			auto portals = aNavMesh.BuildPortals(path, GetPosition(), aGoalPosition);
			myPath = aNavMesh.RunFunnel(portals, aGoalPosition);
			SetNextWaypoint();
		}
		else
		{
			myPath.clear();
			myCurrentWaypoint = 0;
		}

	}

	if (myCurrentWaypoint >= myPath.size())
	{
		return;
	}

	Tga::Vector2f direction = myPath[myCurrentWaypoint] - mySpriteInstance->spriteInstanceData.myPosition;
	float distance = direction.Length();
	if (distance < 6.0f)
	{
		myCurrentWaypoint++;
	}
	direction.Normalize();
	myForward = direction * mySpeed;

	mySpriteInstance->spriteInstanceData.myPosition += (myForward * aTimeDelta);
}

void Follower::SetNextWaypoint()
{
	myCurrentWaypoint = 0;
}

void Follower::RenderPath(Tga::DebugDrawer& aDebugDrawer)
{
	for (int i = 1; i < myPath.size(); ++i)
	{
		aDebugDrawer.DrawLine(myPath[i - 1], myPath[i], Palette::BrickRed);
	}
}
