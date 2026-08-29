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
	Mani::Ref<Terrain> terrain = registry.findSingle<Terrain>();
	MANI_ASSERT(terrain.isValid(), "Terrain is exptected here.");
	
	const float edge = terrain->grid.cellSize * Gameplay::TERRAIN_WIDTH;

	bool hasWon = false;
	for (const auto [entityId, _, position] : Mani::ECS::View<Player, Mani::Position>(registry))
	{
		hasWon |= position.x >= edge;
	};
	
	if (hasWon)
	{
		GameFlow::gameSuccess(registry);
	}
}
