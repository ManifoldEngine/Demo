#include "MovementSFXSystem.h"

#include <Core/ManiTime.h>

#include <Resources/Resources.h>

#include <FMod/FMod.h>
#include <FMod/Resources/FModSound.h>
#include <FMod/Components/FModChannel.h>

#include <Demo/Movement.h>
#include <Demo/MovementSFX.h>
#include <Demo/Constants.h>
#include <Demo/PlayerSystem.h>

constexpr std::string_view STEP_SFX = "Demo/Assets/SFX/step.wav";
constexpr std::string_view JUMP_SFX = "Demo/Assets/SFX/jump.wav";

struct MovementSFXSystem::Storage
{
	Mani::ECS::EntityId stepResourceId = Mani::ECS::INVALID_ID;
	Mani::ECS::EntityId jumpResourceId = Mani::ECS::INVALID_ID;
};

void MovementSFXSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.initializeDependency<PlayerSystem>();

	Mani::Ref<Storage> storage = registry.addSingle<Storage>();
	storage->stepResourceId = Mani::Resources::loadSync<Mani::FModSound>(registry, STEP_SFX, DemoResourceTags::GAME);
	storage->jumpResourceId = Mani::Resources::loadSync<Mani::FModSound>(registry, JUMP_SFX, DemoResourceTags::GAME);

	Mani::ECS::CommandScope cmd(registry);
	for (auto [id, movement, movementSFX] : Mani::ECS::View<Movement, MovementSFX>(registry))
	{
		movementSFX.stepChannelId = registry.create();
		cmd.add<Mani::FModChannel>(movementSFX.stepChannelId, Mani::FModChannel{ .resourceId = storage->stepResourceId, .isLooping = false });
		movementSFX.jumpChannelId = registry.create();
		cmd.add<Mani::FModChannel>(movementSFX.jumpChannelId, Mani::FModChannel{ .resourceId = storage->jumpResourceId, .isLooping = false });
	}
}

void MovementSFXSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	registry.removeSingle<Storage>();
	Mani::ECS::CommandScope cmd(registry);
	for (auto [id, movement, movementSFX] : Mani::ECS::View<Movement, MovementSFX>(registry))
	{
		registry.deferDestroy(movementSFX.stepChannelId);
		registry.deferDestroy(movementSFX.jumpChannelId);
	}
}

void MovementSFXSystem::tick(Mani::ECS::Registry& registry)
{
	Mani::Ref<Mani::Time> time = registry.getSingle<Mani::Time>();
	Mani::Ref<Storage> storage = registry.getSingle<Storage>();

	Mani::ECS::View<Movement, MovementSFX> view(registry);
	for (const auto [entityId, movement, movementSFX] : view)
	{
		if (!movement.isFalling && Mani::Math::abs(movement.velocity.x) > Gameplay::MINIMUM_VELOCITY)
		{
			movementSFX.elapsed += time->delta;
			if (movementSFX.elapsed > movementSFX.rate)
			{
				movementSFX.elapsed = 0.f;
				Mani::FModControls::play(registry, movementSFX.stepChannelId);
				Mani::FModControls::setVolume(registry, movementSFX.stepChannelId, .5f);
			}
		}

		if (movement.isFalling && movement.isFalling != movementSFX.isFallingLastValue)
		{
			Mani::FModControls::play(registry, movementSFX.jumpChannelId);
			Mani::FModControls::setVolume(registry, movementSFX.jumpChannelId, .5f);
		}
		movementSFX.isFallingLastValue = movement.isFalling;
	}
}
