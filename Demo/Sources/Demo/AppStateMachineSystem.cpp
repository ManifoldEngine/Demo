#include "AppStateMachineSystem.h"

#include <Inputs/Inputs.h>

#include <Demo/AppState.h>
#include <Demo/GameSystem.h>
#include <Demo/UI/GameoverUISystem.h>
#include <Demo/UI/GameSuccessUISystem.h>

void onStateExit(Mani::ECS::Registry& registry, EAppState state)
{
	Mani::Application& app = Mani::Application::get();
	Mani::World& world = app.getWorld();

	switch (state)
	{
		case EAppState::Game:
		{
			world.destroySystem<GameSystem>();
			break;
		}

		case EAppState::GameSuccess:
		{
			world.destroySystem<GameSuccessUISystem>();
			break;
		}

		case EAppState::GameOver:
		{
			world.destroySystem<GameoverUISystem>();
			break;
		}
	}
}

void onStateEnter(Mani::ECS::Registry& registry, EAppState state)
{
	Mani::Application& app = Mani::Application::get();
	Mani::World& world = app.getWorld();

	switch (state)
	{
		case EAppState::Game:
		{
			world.createSystem<GameSystem>();
			break;
		}

		case EAppState::GameSuccess:
		{
			world.createSystem<GameSuccessUISystem>();
			break;
		}

		case EAppState::GameOver:
		{
			world.createSystem<GameoverUISystem>();
			break;
		}

		case EAppState::End:
		{
			app.stop();
			break;
		}
	}
}

const std::string ACTION_EXIT = "exit";
struct AppExitHandler {};

void AppStateMachineSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	const Mani::ECS::EntityId exitHandlerId = registry.create();
	registry.addMany<AppExitHandler, Mani::InputUser>(exitHandlerId);
	Mani::Inputs::addAction(registry, exitHandlerId, ACTION_EXIT, Mani::EInputHints::Keyboard_Escape);
	Mani::Inputs::assignAllDevices(registry, exitHandlerId);

	registry.addSingle<AppState>();
}

void AppStateMachineSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.destroySystem<GameSuccessUISystem>();
	world.destroySystem<GameoverUISystem>();
	world.destroySystem<GameSystem>();
}

void AppStateMachineSystem::tick(Mani::ECS::Registry& registry)
{
	for (const auto [entityId, _0, _1] : Mani::ECS::View<AppExitHandler, Mani::InputUser>(registry))
	{
		const Mani::InputAction& exit = Mani::Inputs::getAction(registry, entityId, ACTION_EXIT);
		if (exit.pressed())
		{
			AppState::requestState(registry, EAppState::End);
		}
	}

	AppState stateCopy = *registry.getSingle<AppState>();
	if (stateCopy.pending != stateCopy.current)
	{
		onStateExit(registry, stateCopy.current);
		registry.getSingle<AppState>()->current = stateCopy.pending;
		onStateEnter(registry, stateCopy.pending);
	}
}
