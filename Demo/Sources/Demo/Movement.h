#pragma once

#include <Core/Vec.h>

struct Movement
{
	float mass = 1.f;
	float maxSpeed = 4.f;
	float groundFriction = .99f;
	bool isFalling = false;
	Mani::Vec3f force = Mani::VEC3F::ZERO;
	Mani::Vec3f acceleration = Mani::VEC3F::ZERO;
	Mani::Vec3f velocity = Mani::VEC3F::ZERO;
};