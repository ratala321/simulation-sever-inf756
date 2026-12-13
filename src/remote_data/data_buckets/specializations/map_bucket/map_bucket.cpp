#include "map_bucket.h"

#include <algorithm>

namespace SCS
{

template<>
template<>
std::optional<SimMapBucket::GameData> SimMapBucket::find(const SCS::MapId mapId)
{
	const auto& maps = getBucket();

	auto it = std::find_if(std::begin(maps), std::end(maps), [mapId](const auto& map) {return map.id == mapId; });

	if (it == std::end(maps))
	{
		return std::nullopt;
	}

	return *it;
}

};
