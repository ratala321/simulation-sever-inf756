#include "ruleset_client.h"

#include "ruleset_serialization.h"

#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

namespace SCS
{

template <>
std::optional<RulesetBucket::GameDataContainer> GameDataClient::getData<RulesetBucket::GameDataContainer>(std::string_view route)
{
	return getData<RulesetBucket::GameDataContainer>(route, SCS::Simulation::deserializeRulesets);
}

};
