#pragma once
#include <stdafx.h>
#include <random>

namespace GameShared
{
	static unsigned int ourSpriteSharedDataIds = 0;

	struct sSpriteInstance
	{
		bool markedForDestroy = false;
		unsigned int spriteSharedId;
		Tga::Sprite2DInstanceData spriteInstanceData = {};

		bool operator==(const sSpriteInstance& aOther) const noexcept
		{
			return spriteSharedId == aOther.spriteSharedId;
		}
	};

	struct sDirections
	{
		Tga::Vector2f north{ 0.000000f	,	1.000000f };
		Tga::Vector2f northEast{ 0.707107f	,	0.707107f };
		Tga::Vector2f east{ 1.000000f	,	0.000000f };
		Tga::Vector2f southEast{ 0.707107f	,	-0.707107f };
		Tga::Vector2f south{ 0.000000f	,	-1.000000f };
		Tga::Vector2f southWest{ -0.707107f	,	-0.707107f };
		Tga::Vector2f west{ -1.000000f	,	0.000000f };
		Tga::Vector2f northWest{ -0.707107f	,	0.707107f };
	};

	enum class Key
	{
		W = 0x57,
		D = 0x44,
		S = 0x53,
		A = 0x41
	};

	static int GetRandomInt(int aMin, int aMax)
	{
		static std::mt19937 rng(std::random_device{}());
		std::uniform_int_distribution<int> dist(aMin, aMax);
		return dist(rng);
	}

	static void WrapAround(Tga::Vector2f& aPosition, const Tga::Vector2f& aResolution)
	{
		if (aPosition.x < 0)
		{
			aPosition.x = aResolution.x;
		}
		else if (aPosition.x > aResolution.x)
		{
			aPosition.x = 0;
		}
		else if (aPosition.y < 0)
		{
			aPosition.y = aResolution.y;
		}
		else if (aPosition.y > aResolution.y)
		{
			aPosition.y = 0;
		}
	}

}