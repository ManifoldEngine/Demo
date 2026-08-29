#include "AppSystem.h"

#include <Core/FileSystem.h>
#include <Core/TimeSystem.h>

#include <Animation/AnimationSystem.h>

#include <Camera/Camera.h>
#include <Camera/CameraSystem.h>

#include <Inputs/InputSystem.h>
#include <Inputs/Inputs.h>

#include <Resources/Resources.h>

#include <UI/UISystem.h>

#include <OpenGL/OpenGLUIRenderer.h>
#include <OpenGL/Resources/OpenGLClearColor.h>

#include <FMod/FMod.h>
#include <FMod/Resources/FModSound.h>
#include <FMod/Components/FModChannel.h>

#include <RenderAPI/Texture.h>
#include <RenderAPI/Material.h>

#include <Demo/AppContext.h>
#include <Demo/AppStateMachineSystem.h>
#include <Demo/Constants.h>

constexpr Mani::Vec4f CLEAR_COLOR = Mani::Vec4f{ 54.f / 255.f, 84.f / 255.f, 125.f / 255.f, 1.0f };

using AppSystemsSet = Mani::TypeList<
	Mani::AnimationSystem,
	Mani::TimeSystem,
	Mani::InputSystem,
	Mani::UISystem,
	Mani::OpenGLUIRendererSystem,
	AppStateMachineSystem
>;

void AppSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.initializeDependency<Mani::CameraSystem>();

	Mani::OpenGLClearColor& clearColor = *registry.getSingle<Mani::OpenGLClearColor>();
	clearColor.color = CLEAR_COLOR;

	const Mani::ECS::EntityId cameraId = Mani::Cameras::createMainCamera(registry);

	Mani::Ref<Mani::Camera> camera = registry.get<Mani::Camera>(cameraId);
	camera->mode = Mani::ECameraMode::Orthographic;

	camera->useVirtualResolution = true;
	camera->pixelsPerUnit = 64;
	camera->virtualWidth = 1280.f;
	camera->virtualHeight = 720.f;

	world.createSystems(AppSystemsSet{});

	Mani::ECS::EntityId musicResourceId = Mani::Resources::loadSync<Mani::FModSound>(registry, "Demo/Assets/SFX/mountain.wav", Mani::GLOBAL_RESOURCE_TAG);

	{
		// app resources
		Mani::Material material
		{
			.name = "Foreground",
			.shaderPath = ShaderPaths::SPRITE,
			.shaderParam_Vec4f_values = {{ Mani::ShaderNames::MANI_COLOR, Mani::VEC4F::ONE }},
		};
		const auto materialId = Mani::Resources::inject<Mani::Material>(registry, std::move(material));
		Mani::Ref<AppContext> appContext = registry.addSingle<AppContext>();
		appContext->spriteMaterialId = materialId;

		appContext->musicChannelId = registry.create();
		registry.add<Mani::FModChannel>(appContext->musicChannelId, Mani::FModChannel
		{
			.resourceId = musicResourceId,
			.isLooping = true,
		});

		Mani::FModControls::play(registry, appContext->musicChannelId);
		Mani::FModControls::setVolume(registry, appContext->musicChannelId, 0.5f);
	}
}

void AppSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Mani::Resources::unloadAll(registry);
	world.destroySystems(AppSystemsSet{});
}
