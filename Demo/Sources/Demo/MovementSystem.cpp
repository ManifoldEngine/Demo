#include "MovementSystem.h"

#include <Core/Async/Parallel.h>
#include <Core/ManiMaths.h>
#include <Core/ManiTime.h>

#include <Demo/Movement.h>
#include <Demo/Constants.h>

#include <ManiMaths/Fwd.h>

void MovementSystem::tick(Mani::ECS::Registry& registry)
{
	const Mani::Time& time = *registry.getSingle<Mani::Time>();

	Mani::ECS::View<Movement, Mani::Position> view(registry);
	Mani::parallelFor(view, [&](const auto entityId, size_t threadIndex)
	{
		Mani::Position& position = registry.getRef<Mani::Position>(entityId);
		Movement& movement = registry.getRef<Movement>(entityId);

		MANI_ASSERT(movement.mass >  FLT_EPSILON, "Mass cannot be 0");
		Mani::Vec3f acceleration = movement.force / movement.mass;
		if (!movement.isFalling)
		{
			const float speedSquared = movement.velocity.lengthSquared();
			if (speedSquared < Gameplay::MINIMUM_VELOCITY)
			{
				movement.velocity = Mani::VEC3F::ZERO;
			}
			else 
			{
				acceleration -= movement.velocity.normalize() * (movement.groundFriction * movement.mass * Gameplay::GRAVITY_FORCE);
			}
		}
		
		movement.velocity += acceleration * time.delta;

		movement.velocity.x = Mani::Math::clamp(movement.velocity.x, -movement.maxSpeed, movement.maxSpeed);
		position.value += movement.velocity * time.delta;

		// clear forces
		movement.force = Mani::VEC3F::ZERO;
	});
}
