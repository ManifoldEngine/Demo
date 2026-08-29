#pragma once

#include <Core/ECS/Entity.h>

struct AppContext
{
	Mani::ECS::EntityId spriteMaterialId = Mani::ECS::INVALID_ID;
	Mani::ECS::EntityId musicChannelId = Mani::ECS::INVALID_ID;

	static Mani::ECS::EntityId getSpriteMaterialId(const Mani::ECS::Registry& registry)
	{
		Mani::Ref<const AppContext> context = registry.getSingle<AppContext>();
		return context->spriteMaterialId;
	}
};