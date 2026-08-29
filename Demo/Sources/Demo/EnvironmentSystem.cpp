#include "EnvironmentSystem.h"

#include <Camera/Camera.h>

#include <RenderAPI/Components/MeshRendering.h>
#include <RenderAPI/Shader.h>
#include <RenderAPI/Colors.h>
#include <RenderAPI/Sprite.h>
#include <RenderAPI/Texture.h>
#include <RenderAPI/Material.h>

#include <Demo/Constants.h>
#include <Demo/AppContext.h>

constexpr std::string_view BACKGROUND_SPRITE = "Demo/Assets/Textures/Background.png";
constexpr std::string_view BACKGROUND2_SPRITE = "Demo/Assets/Textures/Background2.png";
constexpr std::string_view BACKGROUND3_SPRITE = "Demo/Assets/Textures/mountains.png";
constexpr std::string_view FOREGROUND_SPRITE = "Demo/Assets/Textures/Foreground.png";

struct Environement {};
struct Parallax 
{
	float factor = 0.05f;
};

constexpr float tpu = 16.f;
constexpr float width = 5000.f;
constexpr float height = 352.f;
	
constexpr float xPosition =				width  / tpu * .50f;
constexpr float yPositionTrees =		height / tpu * .05f;
constexpr float xPositionMountains =	width  / tpu * .50f;
constexpr float yPositionMountains =	height / tpu * .25f;
constexpr Mani::Vec2f size = { width / tpu, height / tpu };

void EnvironmentSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	const Mani::ECS::EntityId materialId = AppContext::getSpriteMaterialId(registry);

	{
		// foreground
		const auto entityId = registry.create();
		auto [position, rotation, scale] = registry.addMany<Mani::Position, Mani::Rotation, Mani::Scale>(entityId);
		*position = Mani::VEC3F::FORWARD * Z::BACKGROUND;
		position->x = xPosition;
		position->y = yPositionTrees;
		
		const auto textureId = Mani::Resources::load<Mani::Texture>(registry, FOREGROUND_SPRITE, DemoResourceTags::GAME);
		Mani::Sprites::addRendering(registry, entityId, size, textureId, materialId, DemoResourceTags::GAME);
		registry.add<Environement>(entityId);
	}


	{
		// background
		const auto entityId = registry.create();
		auto [position, rotation, scale] = registry.addMany<Mani::Position, Mani::Rotation, Mani::Scale>(entityId);
		*position = Mani::VEC3F::FORWARD * Z::BACKGROUND;
		position->x = xPosition;
		position->y = yPositionTrees;

		const auto textureId = Mani::Resources::load<Mani::Texture>(registry, BACKGROUND_SPRITE, DemoResourceTags::GAME);
		Mani::Sprites::addRendering(registry, entityId, size, textureId, materialId, DemoResourceTags::GAME);
		registry.add<Environement>(entityId);
	}

	{
		// parallax background
		const auto entityId = registry.create();
		auto [position, rotation, scale] = registry.addMany<Mani::Position, Mani::Rotation, Mani::Scale>(entityId);
		*position = Mani::VEC3F::FORWARD * Z::BACKGROUND;
		position->x = xPosition;
		position->y = yPositionTrees;

		const auto textureId = Mani::Resources::load<Mani::Texture>(registry, BACKGROUND2_SPRITE, DemoResourceTags::GAME);
		Mani::Sprites::addRendering(registry, entityId, size, textureId, materialId, DemoResourceTags::GAME);

		registry.add<Environement>(entityId);
		registry.add<Parallax>(entityId, 0.05f);
		Mani::Ref<Mani::MeshRendering> rendering = registry.get<Mani::MeshRendering>(entityId);
		rendering->shaderParameters[Mani::ShaderNames::MANI_COLOR] = Mani::Vec4f{ .4f, .4f, .4f, 0.30f };
	}

	{
		// parallax background
		const auto entityId = registry.create();
		auto [position, rotation, scale] = registry.addMany<Mani::Position, Mani::Rotation, Mani::Scale>(entityId);
		*position = Mani::VEC3F::FORWARD * Z::BACKGROUND;
		position->x = xPosition;
		position->y = yPositionMountains;

		const auto textureId = Mani::Resources::load<Mani::Texture>(registry, BACKGROUND3_SPRITE, DemoResourceTags::GAME);

		Mani::Sprites::addRendering(registry, entityId, size, textureId, materialId, DemoResourceTags::GAME);

		registry.add<Environement>(entityId);
		registry.add<Parallax>(entityId, 0.05f);
		Mani::Ref<Mani::MeshRendering> rendering = registry.get<Mani::MeshRendering>(entityId);
		rendering->shaderParameters[Mani::ShaderNames::MANI_COLOR] = Mani::Vec4f{ 1.f, 1.f, 1.f, 0.65f };
	}
}

void EnvironmentSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Mani::ECS::View<Environement> view(registry);
	for (const auto [entityId, _] : view)
	{
		registry.deferDestroy(entityId);
	}
}

void EnvironmentSystem::tick(Mani::ECS::Registry& registry)
{
	const auto cameraId = Mani::Cameras::getMainCameraId(registry);
	Mani::Ref<Mani::Position> cameraPos = registry.get<Mani::Position>(cameraId);

	Mani::ECS::View<Parallax, Mani::Position> view(registry);
	for (const auto [entityId, parallax, position] : view)
	{
		position.x = xPositionMountains - cameraPos->x * parallax.factor;
	}
}
