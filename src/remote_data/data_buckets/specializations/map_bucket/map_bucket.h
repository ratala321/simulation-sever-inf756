#ifndef SCS_MAP_BUCKET
#define SCS_MAP_BUCKET

#include "game_data_bucket.h"

#include "simulation_definitions.h"
#include "simulation_map.h"

#include <optional>
#include <vector>

namespace SCS
{

using SimMapBucket = GameDataBucket<Simulation::SimulationMap, std::vector>;

template<>
template<>
std::optional<SimMapBucket::GameData> SimMapBucket::find(const SCS::MapId mapId);

};

#endif // !SCS_MAP_BUCKET

