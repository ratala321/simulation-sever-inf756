#ifndef SCS_RULESET_CLIENT
#define SCS_RULESET_CLIENT

#include "game_data_client.h"
#include "ruleset_bucket.h"

#include <string_view>

namespace SCS
{

template <>
std::optional<RulesetBucket::GameDataContainer> GameDataClient::getData<RulesetBucket::GameDataContainer>(std::string_view route);

};

#endif // !SCS_RULESET_CLIENT
