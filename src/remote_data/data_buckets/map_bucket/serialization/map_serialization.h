#ifndef SCS_SIMULATION_MAP_SERIALIZATION
#define SCS_SIMULATION_MAP_SERIALIZATION

#include "simulation_map.h"

#include <string>
#include <string_view>

namespace SCS::Simulation
{
	std::string serializeMaps(const std::vector<SimulationMap>& maps);
	std::vector<SimulationMap> deserializeMaps(std::string_view jsonMap);

	std::string serializeMap(const SimulationMap& map);
	SimulationMap deserializeMap(const std::string_view jsonMap);
}

#endif // !SCS_SIMULATION_MAP_SERIALIZATION
