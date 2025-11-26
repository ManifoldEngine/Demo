#include "GravitySystem.h"
#include <Core/Async/Parallel.h>
#include <Demo/Movement.h>
#include <Demo/Constants.h>

void GravitySystem::tick(Mani::ECS::Registry& registry)
{
	Mani::ECS::View<Movement> view(registry);
	Mani::parallelFor(view, [&](const auto entityId, size_t threadIndex) 
	{
		Movement& movement = registry.getRef<Movement>(entityId);
		movement.force += Mani::VEC3F::DOWN * Gameplay::GRAVITY_FORCE;
	});
}
