#ifndef SCS_SIMULATION_RULESET_SERIALIZATION
#define SCS_SIMULATION_RULESET_SERIALIZATION

#include "ruleset.h"

#include <string>
#include <string_view>
#include <vector>

namespace SCS::Simulation
{

struct invalid_object_rules_type {};

std::string serializeRulesets(const std::vector<Simulation::Ruleset>& rulesets);
std::vector<Simulation::Ruleset> deserializeRulesets(std::string_view jsonRuleset);

std::string serializeRuleset(const Simulation::Ruleset& ruleset);
Simulation::Ruleset deserializeRuleset(const std::string_view jsonRuleset);

};

#endif // !SCS_SIMULATION_RULESET_SERIALIZATION