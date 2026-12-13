#ifndef SCS_SIMULATION_GAMEPLAY_WORLD_OBJECT
#define SCS_SIMULATION_GAMEPLAY_WORLD_OBJECT

#include "position2d.h"

#include <atomic>
#include <cstdint>

namespace SCS
{

// TODO SCS-59: make it a strong type, there's currently two switch case to maintain, and it's error prone.
enum class WorldObjectType : int32_t
{
	Cheese = 0,
	Count,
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