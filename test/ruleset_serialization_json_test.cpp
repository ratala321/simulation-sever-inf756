#include "ruleset_serialization.h"

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

using namespace SCS::Simulation;

class RulesetSerializationJsonTestSuite : public ::testing::Test {};

TEST_F(RulesetSerializationJsonTestSuite, SerializeRulesetLoopback)
{
	Ruleset base{
		.id = 123,
		.name = "base test",
		.description = "a test description!",
		.servorTick = 1'000,
		.maxSimulationTime = 60'000,
		.objectRules = { CheeseRules{ .hunger = 22 } }
	};

	std::string temp = serializeRuleset(base);
	Ruleset result = deserializeRuleset(temp);

	EXPECT_TRUE(base == result);
}
