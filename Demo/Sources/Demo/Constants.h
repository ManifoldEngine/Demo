#pragma once

#include <string>

namespace ShaderPaths
{
	constexpr std::string_view SPRITE = "Engine/Assets/Shaders/sprite.shader";
}

namespace DemoResourceTags
{
	constexpr uint32_t GAME = 1;
}

namespace Gameplay
{
	constexpr int TERRAIN_WIDTH = 269;
	constexpr int TERRAIN_HEIGHT = 22;

	constexpr float GRAVITY_FORCE = 9.8f;
	constexpr float MINIMUM_VELOCITY = 0.01f;
}

namespace Metrics
{
	constexpr Mani::Vec2f TILE_SIZE = Mani::Vec2f{ 1.f, 1.f };
}

namespace Z
{
	constexpr float TERRAIN = 1.f;
	constexpr float BACKGROUND = 2.f;
}