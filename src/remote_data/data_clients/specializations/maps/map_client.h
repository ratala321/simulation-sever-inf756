#ifndef SCS_MAP_CLIENT
#define SCS_MAP_CLIENT

#include "game_data_client.h"
#include "map_bucket.h"

namespace SCS
{

template <>
std::optional<MapBucket::Maps> GameDataClient::getData<MapBucket::Maps>();

};

#endif // !SCS_MAP_CLIENT
