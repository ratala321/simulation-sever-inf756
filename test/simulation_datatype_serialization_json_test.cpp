#include "simulation_datatype_serialization_json.h"

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

using namespace SCS;

TEST(MouseJsonTest, SerializesAndDeserializesFullMouseWithContextualState)
{
	Mouse original{
		.id = 7,
		.state = MouseState{
			.hunger = 25,
			.sanity = 80,
			.alive = true,
		},
		.position = Position{ .x = 4, .y = 9 },
		.contextualState = ContextualState{ .fight = true },
		.aiAlgorithm = AiAlgorithm::rightWall,
	};

	const nlohmann::json j = original;
	const std::string wire = j.dump();
	const auto parsed = nlohmann::json::parse(wire);
	const auto restored = parsed.get<Mouse>();

	EXPECT_EQ(parsed.at("aiAlgorithm").get<int32_t>(), 1);
	EXPECT_EQ(restored.id, 7);
	EXPECT_EQ(restored.state.hunger, 25);
	EXPECT_EQ(restored.state.sanity, 80);
	EXPECT_TRUE(restored.state.alive);
	EXPECT_EQ(restored.position.x, 4);
	EXPECT_EQ(restored.position.y, 9);
	EXPECT_EQ(restored.aiAlgorithm, AiAlgorithm::rightWall);
	ASSERT_TRUE(restored.contextualState.has_value());
	ASSERT_TRUE(restored.contextualState->fight.has_value());
	EXPECT_TRUE(*restored.contextualState->fight);
}

TEST(MouseJsonTest, OmitsContextualStateWhenNulloptAndRestoresAsNullopt)
{
	Mouse original{
		.id = 2,
		.state = MouseState{
			.hunger = 50,
			.sanity = 50,
			.alive = false,
		},
		.position = Position{ .x = -1, .y = 3 },
		.contextualState = std::nullopt,
		.aiAlgorithm = AiAlgorithm::random,
	};

	const nlohmann::json j = original;
	EXPECT_FALSE(j.contains("contextualState"));

	const auto restored = nlohmann::json::parse(j.dump()).get<Mouse>();
	EXPECT_FALSE(restored.contextualState.has_value());
	EXPECT_FALSE(restored.state.alive);
	EXPECT_EQ(restored.aiAlgorithm, AiAlgorithm::random);
}

TEST(MouseJsonTest, SerializesAndDeserializesContextualStateWithNulloptFight)
{
	Mouse original{
		.id = 3,
		.state = MouseState{
			.hunger = 10,
			.sanity = 95,
			.alive = true,
		},
		.position = Position{ .x = 0, .y = 0 },
		.contextualState = ContextualState{ .fight = std::nullopt },
		.aiAlgorithm = AiAlgorithm::random,
	};

	const nlohmann::json j = original;
	ASSERT_TRUE(j.contains("contextualState"));
	EXPECT_TRUE(j.at("contextualState").is_object());
	EXPECT_FALSE(j.at("contextualState").contains("fight"));

	const auto restored = nlohmann::json::parse(j.dump()).get<Mouse>();
	ASSERT_TRUE(restored.contextualState.has_value());
	EXPECT_FALSE(restored.contextualState->fight.has_value());
}

TEST(MouseJsonTest, DeserializesNullAndMissingFightAsNullopt)
{
	constexpr const char* jsonText = R"({
		"id": 5,
		"state": { "hunger": 60, "sanity": 40, "alive": true },
		"position": { "x": 2, "y": 8 },
		"contextualState": { "fight": null },
		"aiAlgorithm": 1
	})";

	const auto restored = nlohmann::json::parse(jsonText).get<Mouse>();
	ASSERT_TRUE(restored.contextualState.has_value());
	EXPECT_FALSE(restored.contextualState->fight.has_value());
	EXPECT_EQ(restored.aiAlgorithm, AiAlgorithm::rightWall);
}

TEST(MouseJsonTest, MissingRequiredMouseFieldThrowsOutOfRange)
{
	constexpr const char* missingStateJson = R"({
		"id": 1,
		"position": { "x": 0, "y": 0 },
		"aiAlgorithm": 0
	})";

	EXPECT_THROW((void)nlohmann::json::parse(missingStateJson).get<Mouse>(), nlohmann::json::out_of_range);
}

TEST(WorldObjectJsonTest, SerializesAndDeserializesWorldObject)
{
	WorldObject original{
		.id = 101,
		.type = WorldObjectType::Cheese,
		.position = Position{ .x = 6, .y = 12 },
	};

	const nlohmann::json j = original;
	const std::string wire = j.dump();
	const auto parsed = nlohmann::json::parse(wire);
	const auto restored = parsed.get<WorldObject>();

	EXPECT_EQ(parsed.at("type").get<int32_t>(), 0);
	EXPECT_EQ(restored.id, 101);
	EXPECT_EQ(restored.type, WorldObjectType::Cheese);
	EXPECT_EQ(restored.position.x, 6);
	EXPECT_EQ(restored.position.y, 12);
}

TEST(WorldObjectJsonTest, SerializesAndDeserializesWorldObjectVector)
{
	const std::vector<WorldObject> objects{
		WorldObject{ .id = 1, .type = WorldObjectType::Cheese, .position = Position{ .x = 1, .y = 1 } },
		WorldObject{ .id = 2, .type = WorldObjectType::Cheese, .position = Position{ .x = 5, .y = 7 } },
	};

	const std::string wire = nlohmann::json(objects).dump();
	const auto restored = nlohmann::json::parse(wire).get<std::vector<WorldObject>>();

	ASSERT_EQ(restored.size(), 2u);
	EXPECT_EQ(restored[0].id, 1);
	EXPECT_EQ(restored[0].position.x, 1);
	EXPECT_EQ(restored[1].id, 2);
	EXPECT_EQ(restored[1].position.y, 7);
}

TEST(WorldObjectJsonTest, InvalidWorldObjectTypeThrowsTypeError)
{
	constexpr const char* badTypeJson = R"({
		"id": 9,
		"type": "Cheese",
		"position": { "x": 0, "y": 0 }
	})";

	EXPECT_THROW((void)nlohmann::json::parse(badTypeJson).get<WorldObject>(), nlohmann::json::type_error);
}