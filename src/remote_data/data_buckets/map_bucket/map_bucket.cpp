#include "map_bucket.h"

#include <algorithm>

namespace SCS
{

const std::optional<Simulation::SimulationMap> MapBucket::findMap(const MapId mapId) const noexcept
{
	auto it = std::find_if(std::begin(maps), std::end(maps), [mapId](const auto& map) {return map.id == mapId; });

	if (it == std::end(maps))
	{
		return std::nullopt;
	}

	return *it;
}

};