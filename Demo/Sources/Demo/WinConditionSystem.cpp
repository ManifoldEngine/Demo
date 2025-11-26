#include "WinConditionSystem.h"

#include <Core/Async/Parallel.h>

#include <Demo/Player.h>
#include <Demo/Terrain.h>
#include <Demo/LevelSystem.h>
#include <Demo/GameFlow.h>
#include <Demo/Constants.h>

void WinConditionSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.initializeDependency<LevelSystem>();
}

void WinConditionSystem::tick(Mani::ECS::Registry& registry)
{
	const Terrain* terrainPtr = registry.getSingle<Terrain>();
	MANI_ASSERT(terrainPtr != nullptr, "Terrain is exptected here.");
	const Terrain& terrain = *terrainPtr;

	const float edge = terrain.grid.cellSize * Gameplay::TERRAIN_WIDTH;

	Mani::ECS::View<Player, Mani::Position> view(registry);
	Mani::parallelFor(view, [&](const auto entityId, size_t threadIndex) 
	{
		const Mani::Position& position = registry.getRef<Mani::Position>(entityId);
		if (position.value.x >= edge)
		{
			GameFlow::gameSuccess(registry);
		}
	});
}
