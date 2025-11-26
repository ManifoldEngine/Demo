#include "MovementSFXSystem.h"

#include <Core/ManiTime.h>

#include <Resources/Resources.h>

#include <FMod/FMod.h>
#include <FMod/Resources/FModSound.h>

#include <Demo/Movement.h>
#include <Demo/MovementSFX.h>
#include <Demo/Constants.h>

constexpr std::string_view STEP_SFX = "Demo/Assets/SFX/step.wav";
constexpr std::string_view JUMP_SFX = "Demo/Assets/SFX/jump.wav";

struct MovementSFXSystem::Storage
{
	Mani::ECS::EntityId stepResourceId = Mani::ECS::INVALID_ID;
	Mani::ECS::EntityId jumpResourceId = Mani::ECS::INVALID_ID;
};

void MovementSFXSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Storage& storage = *registry.addSingle<Storage>();
	storage.stepResourceId = Mani::Resources::loadSync<Mani::FModSound>(registry, STEP_SFX, DemoResourceTags::GAME);
	storage.jumpResourceId = Mani::Resources::loadSync<Mani::FModSound>(registry, JUMP_SFX, DemoResourceTags::GAME);
}

void MovementSFXSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	registry.removeSingle<Storage>();
}

void MovementSFXSystem::tick(Mani::ECS::Registry& registry)
{
	const Mani::Time& time = *registry.getSingle<Mani::Time>();
	const Storage& storage = *registry.getSingle<Storage>();

	Mani::ECS::View<Movement, MovementSFX> view(registry);
	for (const auto entityId : view)
	{
		const Movement& movement = registry.getRef<Movement>(entityId);
		MovementSFX& movementSFX = registry.getRef<MovementSFX>(entityId);
		if (!movement.isFalling && Mani::Math::abs(movement.velocity.x) > Gameplay::MINIMUM_VELOCITY)
		{
			movementSFX.elapsed += time.delta;
			if (movementSFX.elapsed > movementSFX.rate)
			{
				movementSFX.elapsed = 0.f;
				const Mani::ECS::EntityId channelId = Mani::FModStatics::play(registry, storage.stepResourceId);
				Mani::FModStatics::setVolume(registry, channelId, 0.f);
			}
		}

		if (movement.isFalling && movement.isFalling != movementSFX.isFallingLastValue)
		{
			const Mani::ECS::EntityId channelId = Mani::FModStatics::play(registry, storage.jumpResourceId);
			Mani::FModStatics::setVolume(registry, channelId, 0.5f);
		}
		movementSFX.isFallingLastValue = movement.isFalling;
	}
}
