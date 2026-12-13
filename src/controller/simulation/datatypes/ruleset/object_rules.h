#ifndef SCS_SIMULATION_OBJECT_RULES
#define SCS_SIMULATION_OBJECT_RULES

#include "world_object.h"

#include <cstdint>
#include <vector>
#include <variant>

namespace SCS::Simulation
{

template<SCS::WorldObjectType wot>
struct ObjectRules;

template<>
struct ObjectRules<SCS::WorldObjectType::Cheese>
{
	uint16_t hunger = 10;
	std::strong_ordering operator<=>(const ObjectRules<SCS::WorldObjectType::Cheese>& other) const noexcept = default;
};
using CheeseRules = ObjectRules<SCS::WorldObjectType::Cheese>;

// Indexed by WorldObjectType. Meaning if WorldObjectType::Cheese == 0, its rule will be at index 0 of the vector.
using SortedActiveRules = std::vector<std::variant<CheeseRules>>;

using ObjectRulesVariant = std::variant<CheeseRules>;

};

#endif // !SCS_SIMULATION_OBJECT_RULES