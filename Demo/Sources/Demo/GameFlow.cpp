#include "GameFlow.h"

#include <Inputs/Inputs.h>

#include <Demo/AppState.h>
#include <Demo/Player.h>
#include <Demo/GameSystem.h>
#include <Demo/Movement.h>

#include <Demo/UI/GameoverUISystem.h>
#include <Demo/UI/GameSuccessUISystem.h>

constexpr Mani::LogChannel LogGameFlow("GameFlow");

void GameFlow::gameover(Mani::ECS::Registry& registry)
{
	MANI_LOG(LogGameFlow, "GAME OVER!");
	AppState::requestState(registry, EAppState::GameOver);
}

void GameFlow::gameSuccess(Mani::ECS::Registry& registry)
{
	MANI_LOG(LogGameFlow, "WIN!");

	{
		Mani::ECS::CommandScope cmd(registry);
		for (const auto [entityId, _0, _1] : Mani::ECS::View<Player, Mani::InputUser>(registry))
		{
			cmd.remove<Mani::InputUser>(entityId);
		}
	}

	for (const auto [entityId, movement] : Mani::ECS::View<Movement>(registry))
	{
		movement.velocity = Mani::VEC3F::ZERO;
	}

	AppState::requestState(registry, EAppState::GameSuccess);
}

void GameFlow::restart(Mani::ECS::Registry& registry)
{
	MANI_LOG(LogGameFlow, "RESTART!");
	AppState::requestState(registry, EAppState::Game);
}
