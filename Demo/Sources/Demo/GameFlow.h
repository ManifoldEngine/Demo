#pragma once

#include <Core/CoreFwd.h>

namespace GameFlow
{ 
	void gameover(Mani::ECS::Registry& registry);
	void gameSuccess(Mani::ECS::Registry& registry);
	void restart(Mani::ECS::Registry& registry);
	void shutdown(Mani::ECS::Registry& registry);
}