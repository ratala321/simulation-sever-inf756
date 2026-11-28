#ifndef SCS_MAP_CLIENT
#define SCS_MAP_CLIENT

#include "simulation_map.h"

#include <memory>
#include <optional>
#include <vector>

namespace SCS
{

struct failed_to_start_client {};

class MapClient
{
public:
	MapClient();
	~MapClient();

	std::optional<std::vector<Simulation::SimulationMap>> getAllMaps();

private:
	struct Impl;
	std::unique_ptr<Impl> pimpl;
};

};

#endif // !SCS_MAP_CLIENT