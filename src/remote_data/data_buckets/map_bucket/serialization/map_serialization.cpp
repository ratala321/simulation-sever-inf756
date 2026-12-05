#include "map_serialization.h"

#include <nlohmann/json.hpp>

#include <type_traits>

namespace SCS::Simulation
{

void to_json(nlohmann::json& j, TileType tile)
{
	using TileRawType = std::underlying_type_t<TileType>;

	j = static_cast<TileRawType>(tile);
}

void from_json(const nlohmann::json& j, TileType& tile)
{
	using TileRawType = std::underlying_type_t<TileType>;

	tile = static_cast<TileType>(j.get<TileRawType>());
}

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GridConfiguration, width, height)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SimulationMap, id, name, gridConfig, tiles)

std::string serializeMaps(const std::vector<SimulationMap>& maps)
{
	nlohmann::json jsonMap(maps);

	return jsonMap.dump();
}

std::vector<SimulationMap> deserializeMaps(std::string_view jsonMap)
{
	auto parsed = nlohmann::json::parse(jsonMap);

	return parsed.get<std::vector<SimulationMap>>();
}

std::string serializeMap(const SimulationMap& map)
{
	nlohmann::json jsonMap = map;

	return jsonMap.dump();
}

SimulationMap deserializeMap(const std::string& jsonMap)
{
	auto parsed = nlohmann::json::parse(jsonMap);

	return parsed.get<SimulationMap>();
}

};
