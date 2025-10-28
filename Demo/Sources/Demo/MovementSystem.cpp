#include "MovementSystem.h"

#include <Core/Async/Parallel.h>
#include <Core/ManiMaths.h>
#include <Core/ManiTime.h>

#include <Demo/Movement.h>

#include <ManiMaths/Fwd.h>

void MovementSystem::tick(Mani::ECS::Registry& registry)
{
	const Mani::Time& time = *registry.getSingle<Mani::Time>();

	Mani::ECS::View<Movement, Mani::Position> view(registry);
	Mani::parallelFor(view, [&](const auto entityId, size_t threadIndex)
	{
		Mani::Position& position = registry.getRef<Mani::Position>(entityId);
		Movement& movement = registry.getRef<Movement>(entityId);

		movement.acceleration += movement.force / movement.mass;
		movement.force = Mani::VEC3F::ZERO;

		movement.velocity += movement.acceleration * time.delta;
		movement.velocity.x *= Mani::Math::pow(1.f - movement.groundFriction, time.delta);


		movement.velocity = Mani::clampLenght(movement.velocity, 0.f, movement.maxSpeed);
		position.value += movement.velocity * time.delta;

		movement.acceleration = Mani::VEC3F::ZERO;
	});
}
