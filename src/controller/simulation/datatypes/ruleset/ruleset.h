#ifndef SCS_SIMULATION_RULESET
#define SCS_SIMULATION_RULESET

#include "object_rules.h"

#include "simulation_definitions.h"

#include <cstdint>
#include <string>
#include <vector>

namespace SCS::Simulation
{

struct Ruleset
{
	uint32_t id;
	std::string name;
	std::string description;
	SCS::SimMilliseconds servorTick;
	SCS::SimMilliseconds maxSimulationTime;
	std::vector<ObjectRulesVariant> objectRules;
	std::strong_ordering operator<=>(const Ruleset& other) const noexcept = default;
};

};

#endif // !SCS_SIMULATION_RULESET