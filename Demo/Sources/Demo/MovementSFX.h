#pragma once

#include <Core/ECS/Entity.h>

struct MovementSFX
{
	float rate = 1.f / 5.f;
	float elapsed = 0.f;

	bool isFallingLastValue = false;

	Mani::ECS::EntityId stepChannelId = Mani::ECS::INVALID_ID;
	Mani::ECS::EntityId jumpChannelId = Mani::ECS::INVALID_ID;
};