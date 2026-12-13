#include "map_client.h"

#include "map_serialization.h"

#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

namespace SCS
{

template <>
std::optional<SimMapBucket::GameDataContainer> GameDataClient::getData<SimMapBucket::GameDataContainer>(std::string_view route)
{
	return getData<SimMapBucket::GameDataContainer>(route, SCS::Simulation::deserializeMaps);
}

};
