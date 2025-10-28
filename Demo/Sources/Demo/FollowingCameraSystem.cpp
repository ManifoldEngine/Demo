#include "FollowingCameraSystem.h"

#include <Core/ManiMaths.h>
#include <Core/TimeSystem.h>

#include <Camera/CameraSystem.h>

#include <Demo/Player.h>
#include <Demo/PlayerSystem.h>

#include <ManiMaths/Fwd.h>

using namespace Mani;

constexpr float MINIMUM_DISTANCE = 0.f;
constexpr float MAXIMUM_DISTANCE = 1.f;
constexpr float MINIMUM_SPEED = 0.f;
constexpr float MAXIMUM_SPEED = 5.f;

constexpr float Z_OFFSET = 1.f;

struct FollowingCamera
{
	Mani::ECS::EntityId targetId = Mani::ECS::INVALID_ID;
};

void FollowingCameraSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.initializeDependency<CameraSystem>();
	world.initializeDependency<PlayerSystem>();

	Mani::ECS::View<Player> playerView(registry);
	const Mani::ECS::EntityId playerId = playerView.first();
	MANI_ASSERT(registry.isValid(playerId), "Player id should be valid");

	Mani::ECS::EntityId cameraId = Mani::CameraStatics::getMainCameraId(registry);
	registry.add<FollowingCamera>(cameraId, playerId);
}

void FollowingCameraSystem::tick(Mani::ECS::Registry& registry)
{
	const Time& time = *registry.getSingle<Time>();
	Mani::ECS::View<FollowingCamera, Mani::Position> view(registry);
	for (const auto entityId : view)
	{
		const FollowingCamera& followingCamera = registry.getRef<FollowingCamera>(entityId);
		Mani::Position& cameraPosition = registry.getRef<Mani::Position>(entityId);
		const Mani::Position& targetPosition = registry.getRef<Mani::Position>(followingCamera.targetId);
	
		Vec3f target = targetPosition.value;
		target.z = cameraPosition.value.z;

		const Vec3f delta = target - cameraPosition.value;
		const float length = delta.length();
		if (length <= .1f)
		{
			return;
		}

		const float speed = Mani::mapRanges(
			length,
			MINIMUM_DISTANCE,
			MAXIMUM_DISTANCE,
			MINIMUM_SPEED,
			MAXIMUM_SPEED
		);

		cameraPosition.value += delta.normalize() * speed * time.delta;
	}
}
