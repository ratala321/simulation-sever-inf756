#ifndef SCS_MAP_CLIENT
#define SCS_MAP_CLIENT

#include "game_data_client.h"
#include "map_bucket.h"

#include <string_view>

namespace SCS
{

template <>
std::optional<SimMapBucket::GameDataContainer> GameDataClient::getData<SimMapBucket::GameDataContainer>(std::string_view route);

};

#endif // !SCS_MAP_CLIENT
