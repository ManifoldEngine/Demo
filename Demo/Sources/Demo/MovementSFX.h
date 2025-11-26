#pragma once

struct MovementSFX
{
	float rate = 1.f / 5.f;
	float elapsed = 0.f;

	bool isFallingLastValue = false;
};