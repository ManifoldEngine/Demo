#include "GameFlow.h"

#include <Core/Async/Parallel.h>
#include <Inputs/Inputs.h>

#include <Demo/Player.h>
#include <Demo/GameSystem.h>
#include <Demo/Movement.h>

#include <Demo/UI/GameoverUISystem.h>
#include <Demo/UI/GameSuccessUISystem.h>

constexpr std::string_view LogGameFlow = "GameFlow";

void GameFlow::gameover(Mani::ECS::Registry& registry)
{
	MANI_LOG(LogGameFlow, "GAME OVER!");

	Mani::ECS::View<Player> view(registry);
	for (const auto entityId : view)
	{
		registry.deferDestroy(entityId);
	}

	Mani::Application& app = Mani::Application::get();
	Mani::World& world = app.getWorld();
	world.createSystem<GameoverUISystem>();
}

void GameFlow::gameSuccess(Mani::ECS::Registry& registry)
{
	MANI_LOG(LogGameFlow, "WIN!");

	Mani::Application& app = Mani::Application::get();
	Mani::World& world = app.getWorld();
	world.createSystem<GameSuccessUISystem>();

	Mani::ECS::View<Player, Mani::InputUser> playerView(registry);
	for (const auto entityId : playerView)
	{
		registry.remove<Mani::InputUser>(entityId);
	}

	Mani::ECS::View<Movement> movementView(registry);
	for (const auto entityId : movementView)
	{
		Movement& movement = registry.getRef<Movement>(entityId);
		movement.velocity = Mani::VEC3F::ZERO;
	}
}

void GameFlow::restart(Mani::ECS::Registry& registry)
{
	MANI_LOG(LogGameFlow, "RESTART!");

	Mani::defer([&registry] 
	{
		Mani::Application& app = Mani::Application::get();
		Mani::World& world = app.getWorld();
		world.destroySystem<GameSystem>();

		Mani::defer([&registry] 
		{
			Mani::Application& app = Mani::Application::get();
			Mani::World& world = app.getWorld();
			world.createSystem<GameSystem>();
		});
	});
}

void GameFlow::shutdown(Mani::ECS::Registry& registry)
{
}
