#ifndef SCS_SIMULATION_MAP
#define SCS_SIMULATION_MAP

#include "tile_type.h"
#include "grid_configuration.h"

#include <string>
#include <vector>

namespace SCS::Simulation
{

struct SimulationMap
{
	int32_t id;
	std::string name;
	GridConfiguration gridConfig;
	std::vector<TileType> tiles;
};

};

#endif // !SCS_SIMULATION_MAP
