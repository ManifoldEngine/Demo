#include "SpriteDirectionSystem.h"

#include <Core/Async/Parallel.h>
#include <Demo/Movement.h>

void SpriteDirectionSystem::tick(Mani::ECS::Registry& registry)
{
	Mani::ECS::View<Movement, Mani::Scale> view(registry);
	Mani::parallelFor(view, [&](const auto entityId, size_t threadIndex) 
	{
		const Movement& movement = registry.getRef<Movement>(entityId);
		Mani::Scale& scale = registry.getRef<Mani::Scale>(entityId);

		const bool goingRight = (Mani::VEC3F::RIGHT.x * movement.velocity.x) > 0.f;
		const bool goingLeft = (Mani::VEC3F::RIGHT.x * movement.velocity.x) < 0.f;
		if (goingRight)
		{
			scale.value.x = Mani::VEC3F::RIGHT.x;
		}
		else if (goingLeft)
		{
			scale.value.x = Mani::VEC3F::LEFT.x;
		}
	});
}
