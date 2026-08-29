#pragma once

#include <Core/CoreFwd.h>

enum class EAppState : uint8_t
{
	Boot,
	Game,
	GameSuccess,
	GameOver,
	End,
};

struct AppState
{
	EAppState pending = EAppState::Game;
	EAppState current = EAppState::Boot;

	static void requestState(Mani::ECS::Registry& registry, EAppState state)
	{
		Mani::Ref<AppState> appState = registry.getSingle<AppState>();
		appState->pending = state;
	}

	static EAppState getState(Mani::ECS::Registry& registry)
	{
		return registry.getSingle<AppState>()->current;
	}
};