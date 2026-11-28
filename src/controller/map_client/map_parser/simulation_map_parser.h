#ifndef SCS_SIMULATION_MAP_PARSER
#define SCS_SIMULATION_MAP_PARSER

#include "simulation_map.h"

#include <nlohmann/json_fwd.hpp>

#include <vector>

namespace SCS::Simulation
{

std::vector<SimulationMap> parseSimulationMaps(const nlohmann::json& mapsJson);

SimulationMap parseSimulationMap(const nlohmann::json& mapJson);

};

#endif // !SCS_SIMULATION_MAP_PARSER