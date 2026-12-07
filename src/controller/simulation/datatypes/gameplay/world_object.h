#ifndef SCS_SIMULATION_GAMEPLAY_WORLD_OBJECT
#define SCS_SIMULATION_GAMEPLAY_WORLD_OBJECT

#include "position2d.h"

#include <atomic>
#include <cstdint>

namespace SCS
{

enum class WorldObjectType : int32_t
{
	Cheese = 0,
};

struct WorldObject
{
	constinit static inline std::atomic<int32_t> nextWorldObjectId{ 0 };
	int32_t id = nextWorldObjectId++;
	WorldObjectType type;
	Position position;
};

};

#endif // !SCS_SIMULATION_GAMEPLAY_WORLD_OBJECT