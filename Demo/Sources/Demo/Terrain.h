#pragma once

#include <Demo/Grid.h>

struct Terrain
{
	Grid grid;
};

struct Ground { };
struct Air { };
struct Underground{};

namespace TerrainStatics
{
	const Grid& getGridChecked(const Mani::ECS::Registry& registry);
}