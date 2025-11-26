#include "CollistionSystem.h"

#include <Core/Async/Parallel.h>

#include <RenderAPI/MeshRendering.h>
#include <RenderAPI/Shader.h>
#include <RenderAPI/Colors.h>

#include <Demo/Movement.h>
#include <Demo/LevelSystem.h>
#include <Demo/Terrain.h>
#include <Demo/Player.h>
#include <Demo/GameFlow.h>

constexpr float MIN_Y = -6.f;
constexpr float PLAYER_HALF_Y = .5f;

void CollisionSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.initializeDependency<LevelSystem>();
}

void CollisionSystem::tick(Mani::ECS::Registry& registry)
{
	const Grid& grid = TerrainStatics::getGridChecked(registry);
	Mani::ECS::View<Movement, Mani::Position> view(registry);
	Mani::parallelFor(view, [&](const auto entityId, size_t threadIndex)
	{
		Mani::Position& position = registry.getRef<Mani::Position>(entityId);
		Movement& movement = registry.getRef<Movement>(entityId);

		float groundY = MIN_Y;

		const auto coordinate = GridStatics::worldToGrid(position, grid);
		const Mani::ECS::EntityId cellId = grid.cells[coordinate];
		if (registry.has<Ground>(cellId))
		{
			const Mani::Vec3f cellCenter = GridStatics::gridToWorld(coordinate, grid);
			groundY = cellCenter.y + PLAYER_HALF_Y + grid.cellSize * .5f;
		}

		if (position.value.y <= groundY)
		{
			position.value.y = groundY;
			movement.velocity.y = 0.f;
			movement.isFalling = false;
		}
		else
		{
			movement.isFalling = true;
		}

		if (position.value.y <= MIN_Y && registry.has<Player>(entityId))
		{
			GameFlow::gameover(registry);
		}
	});
}
