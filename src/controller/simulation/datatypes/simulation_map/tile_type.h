#ifndef SCS_SIMULATION_TILE_TYPE
#define SCS_SIMULATION_TILE_TYPE

#include <cstdint>

namespace SCS::Simulation
{

enum class TileType : int32_t
{
	floor = 0,
	wall = 1,
	exit = 2,
};

};

#endif // !SCS_SIMULATION_TILE_TYPE
