#pragma once

#include <Core/Vec.h>

struct Movement
{
	float mass = 1.f;
	float maxSpeed = 6.f;
	float groundFriction = .7f;
	bool isFalling = false;
	Mani::Vec3f force = Mani::VEC3F::ZERO;
	Mani::Vec3f velocity = Mani::VEC3F::ZERO;
};