#include "SpriteDirectionSystem.h"

#include <Core/Async/Parallel.h>
#include <Demo/Movement.h>
#include <Demo/Constants.h>

void SpriteDirectionSystem::tick(Mani::ECS::Registry& registry)
{
	Mani::ECS::View<Movement, Mani::Scale> view(registry);
	Mani::parallelFor(view, [&](const auto entityId, size_t threadIndex) 
	{
		const Movement& movement = registry.getRef<Movement>(entityId);
		Mani::Scale& scale = registry.getRef<Mani::Scale>(entityId);
		const float relativeX = Mani::VEC3F::RIGHT.x * movement.force.x;
		if (relativeX > Gameplay::MINIMUM_VELOCITY)
		{
			// right
			scale.value.x = Mani::VEC3F::RIGHT.x;
		}
		else if (relativeX < -Gameplay::MINIMUM_VELOCITY)
		{
			// left
			scale.value.x = Mani::VEC3F::LEFT.x;
		}
	});
}
