#include "ruleset_serialization.h"

#include "visitor.h"

#include <nlohmann/json.hpp>

#include <type_traits>

namespace SCS::Simulation
{

void to_json(nlohmann::json& j, const ObjectRulesVariant& orv)
{
	j = std::visit(
		SCS::Lang::Visitor{
			[](const CheeseRules& cr)
			{
				return  nlohmann::json
				{
					{ "type", SCS::WorldObjectType::Cheese },
					{ "hunger", cr.hunger }
				};
			}
		},
		orv
	);
}

void from_json(const nlohmann::json& j, ObjectRulesVariant& orv)
{
	using Hunger = decltype(CheeseRules::hunger);

	const SCS::WorldObjectType t = static_cast<WorldObjectType>(
		j.at("type").get<std::underlying_type_t<SCS::WorldObjectType>>()
	);

	switch (t)
	{
	case SCS::WorldObjectType::Cheese:
	{
		const Hunger hunger = j.at("hunger").get<Hunger>();
		orv = CheeseRules{ .hunger = hunger };
		return;

	}
	default:
	{
		throw invalid_object_rules_type{};
		break;
	}
	}
}

void to_json(nlohmann::json& j, const std::vector<ObjectRulesVariant>& orvs)
{
	for (const ObjectRulesVariant& o : orvs)
	{
		nlohmann::json temp;
		to_json(temp, o);
		j.push_back(temp);
	}
}

void from_json(const nlohmann::json& j, std::vector<ObjectRulesVariant>& orvs)
{
	for (auto& jsonOrv : j)
	{
		ObjectRulesVariant temp;
		from_json(jsonOrv, temp);
		orvs.push_back(std::move(temp));
	}
}

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Ruleset, id, name, description, servorTick, maxSimulationTime, objectRules);

std::string serializeRulesets(const std::vector<Ruleset>& rulesets)
{
	nlohmann::json j = rulesets;
	return j.dump();
}

std::vector<Ruleset> deserializeRulesets(std::string_view jsonRulesets)
{
	nlohmann::json j = nlohmann::json::parse(jsonRulesets);
	return j;
}

std::string serializeRuleset(const Ruleset& ruleset)
{
	nlohmann::json j = ruleset;
	return j.dump();
}

Ruleset deserializeRuleset(const std::string_view jsonRuleset)
{
	nlohmann::json j = nlohmann::json::parse(jsonRuleset);
	return j;
}

};
