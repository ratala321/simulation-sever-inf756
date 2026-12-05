#ifndef SCS_SIMULATION_GAMEPLAY_WORLD_OBJECT
#define SCS_SIMULATION_GAMEPLAY_WORLD_OBJECT

#include "position2d.h"
#include <cstdint>

namespace SCS
{

enum class WorldObjectType : int32_t
{
	Cheese = 0,
};

struct WorldObject
{
	int32_t id;
	WorldObjectType type;
	Position position;
};

};

#endif // !SCS_SIMULATION_GAMEPLAY_WORLD_OBJECT