#ifndef SCS_SIMULATION_OBJECT_TYPE
#define SCS_SIMULATION_OBJECT_TYPE

#include <cstdint>

namespace SCS::Simulation
{

enum class ObjectType : uint32_t
{
	WallSconce = 0,
	WoodenTable = 1,
	TreasureChest = 2,
	Wall = 3,
	Door = 4
};

};

#endif // !SCS_SIMULATION_OBJECT_TYPE
