#include "GravitySystem.h"
#include <Core/Async/Parallel.h>
#include <Demo/Movement.h>

constexpr float GRAVITY_FORCE = 9.8f;

void GravitySystem::tick(Mani::ECS::Registry& registry)
{
	Mani::ECS::View<Movement> view(registry);
	Mani::parallelFor(view, [&](const auto entityId, size_t threadIndex) 
	{
		Movement& movement = registry.getRef<Movement>(entityId);
		movement.force += Mani::VEC3F::DOWN * GRAVITY_FORCE;
	});
}
