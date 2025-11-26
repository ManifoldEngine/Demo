#pragma once

#include <Core/CoreFwd.h>

struct Grid
{
	Mani::Vec3f origin = Mani::VEC3F::ZERO;
	float cellSize = 1.f;
	int width = 10;
	Mani::List<Mani::ECS::EntityId> cells;
};

namespace GridStatics
{
	Mani::SizeT worldToGrid(const Mani::Position& position, const Grid& grid);
	Mani::SizeT worldToGrid(const Mani::Vec3f& position, const Grid& grid);

	Mani::Vec3f gridToWorld(Mani::SizeT index, const Grid& grid);
	Mani::Vec3f gridToWorld(Mani::Vec2i cellXY, const Grid& grid);
}