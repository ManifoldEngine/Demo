#pragma once

#include <Core/CoreFwd.h>

struct AnimConfig
{
	Mani::ECS::EntityId idleResourceId = Mani::ECS::INVALID_ID;
	Mani::ECS::EntityId runResourceId = Mani::ECS::INVALID_ID;
	Mani::ECS::EntityId jumpResourceId = Mani::ECS::INVALID_ID;

	const float runSpeed = 1.0f;
	const float jumpDotProduct = 0.2f;
};

struct AnimState
{
	enum class EState : uint8_t
	{
		Spawned = 0,
		Idle,
		Run,
		Jump,
	};

	EState value = EState::Spawned;
};