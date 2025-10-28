#include "Terrain.h"

const Grid& TerrainStatics::getGridChecked(const Mani::ECS::Registry& registry)
{
	const Terrain* terrain = registry.getSingle<Terrain>();
	MANI_ASSERT(terrain != nullptr, "LevelSyste not initialized");
	return terrain->grid;
}
