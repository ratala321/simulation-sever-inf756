#ifndef SCS_SIMULATION_MAP
#define SCS_SIMULATION_MAP

#include "tile_type.h"
#include "grid_configuration.h"

#include "simulation_definitions.h"

#include <string>
#include <vector>

namespace SCS::Simulation
{

struct SimulationMap
{
	SCS::MapId id;
	std::string name;
	GridConfiguration gridConfig;
	std::vector<TileType> tiles;
};

};

#endif // !SCS_SIMULATION_MAP
