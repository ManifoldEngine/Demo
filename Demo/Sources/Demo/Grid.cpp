#include "Grid.h"

Mani::SizeT GridStatics::worldToGrid(const Mani::Position& position, const Grid& grid)
{
	return worldToGrid(position.value, grid);
}

Mani::SizeT GridStatics::worldToGrid(const Mani::Vec3f& position, const Grid& grid)
{
	const Mani::Vec3f local = position - grid.origin;

	int cellX = Mani::Math::maxT(Mani::Math::floorToInt(local.x / grid.cellSize), 0);
	int cellY = Mani::Math::maxT(Mani::Math::floorToInt(local.y / grid.cellSize), 0);

	return static_cast<Mani::SizeT>(cellY * grid.width + cellX);
}

Mani::Vec3f GridStatics::gridToWorld(Mani::SizeT index, const Grid& grid)
{
	const Mani::SizeT cellX = index % grid.width;
	const Mani::SizeT cellY = index / grid.width;

	return Mani::Vec3f{
		grid.origin.x + cellX * grid.cellSize,
		grid.origin.y + cellY * grid.cellSize,
		grid.origin.z,
	};
}

Mani::Vec3f GridStatics::gridToWorld(Mani::Vec2i cellXY, const Grid& grid)
{
	return Mani::Vec3f{
		grid.origin.x + cellXY.x * grid.cellSize,
		grid.origin.y + cellXY.y * grid.cellSize,
		grid.origin.z,
	};
}
