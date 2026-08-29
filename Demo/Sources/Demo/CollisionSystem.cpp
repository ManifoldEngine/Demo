#include "CollisionSystem.h"

#include <Core/ManiTime.h>
#include <Core/Async/Parallel.h>
#include <Core/Profiling/Profiling.h>

#include <RenderAPI/Components/MeshRendering.h>
#include <RenderAPI/Shader.h>
#include <RenderAPI/Colors.h>

#include <Demo/Movement.h>
#include <Demo/LevelSystem.h>
#include <Demo/Terrain.h>
#include <Demo/Player.h>
#include <Demo/GameFlow.h>
#include <Demo/AppState.h>

constexpr float MIN_Y = -6.f;
constexpr float PLAYER_HALF_Y = .5f;

void CollisionSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.initializeDependency<LevelSystem>();
}

void CollisionSystem::tick(Mani::ECS::Registry& registry)
{
	MANI_TIME_SCOPE("CollisionSystem_tick");
	
	const Mani::Ref<Mani::Time>& time = registry.getSingle<Mani::Time>();
	Mani::ECS::View<Movement, Mani::Position> view(registry);
	Mani::parallelFor(view, [&](const auto entityId, Movement& movement, Mani::Position& position)
	{
		Mani::Ref<Terrain> terrain = registry.getSingle<Terrain>();
		
		const Mani::Vec3f feetPosition = position + Mani::VEC3F::DOWN * (PLAYER_HALF_Y + 0.1f);

		const auto coordinate = GridStatics::worldToGrid(feetPosition, terrain->grid);
		if (registry.has<Ground>(terrain->grid.cells[coordinate]))
		{
			const Mani::Vec3f cellCenter = GridStatics::gridToWorld(coordinate, terrain->grid);
			float groundY = cellCenter.y + terrain->grid.cellSize + PLAYER_HALF_Y;

			if (position.y <= groundY)
			{
				position.y = groundY;
				movement.velocity.y = 0.f;
				movement.isFalling = false;
			}
		}
		else
		{
			movement.isFalling = true;
		}

		if (position.y <= MIN_Y && registry.has<Player>(entityId))
		{
			if (AppState::getState(registry) < EAppState::GameOver)
			{
				GameFlow::gameover(registry);
			}
		}
	});
}
