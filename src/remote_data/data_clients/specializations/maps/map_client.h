#ifndef SCS_MAP_CLIENT
#define SCS_MAP_CLIENT

#include "game_data_client.h"
#include "map_bucket.h"

namespace SCS
{

template <>
std::optional<SimMapBucket::GameDataContainer> GameDataClient::getData<SimMapBucket::GameDataContainer>();

};

#endif // !SCS_MAP_CLIENT
