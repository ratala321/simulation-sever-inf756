#include "map_serialization.h"

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <string>
#include <vector>

using namespace SCS::Simulation;

TEST(SimulationMapSerialization, RoundTripMultipleMapsWithIntegerTileTypes)
{
	const std::vector<SimulationMap> maps{
		SimulationMap{
			.id = 1,
			.name = "arena_01",
			.gridConfig = GridConfiguration{ .width = 3, .height = 2 },
			.tiles = {
				TileType::floor, TileType::wall, TileType::floor,
				TileType::floor, TileType::floor, TileType::exit
			}
		},
		SimulationMap{
			.id = 2,
			.name = "arena_02",
			.gridConfig = GridConfiguration{ .width = 2, .height = 1 },
			.tiles = { TileType::wall, TileType::exit }
		}
	};

	const std::string wire = serializeMaps(maps);
	const nlohmann::json rawJson = nlohmann::json::parse(wire);

	ASSERT_TRUE(rawJson.is_array());
	ASSERT_EQ(rawJson.size(), 2u);
	EXPECT_EQ(rawJson[0].at("tiles").at(0).get<int32_t>(), 0);
	EXPECT_EQ(rawJson[0].at("tiles").at(1).get<int32_t>(), 1);
	EXPECT_EQ(rawJson[0].at("tiles").at(5).get<int32_t>(), 2);

	const std::vector<SimulationMap> restored = deserializeMaps(wire);
	ASSERT_EQ(restored.size(), 2u);

	EXPECT_EQ(restored[0].id, 1);
	EXPECT_EQ(restored[0].name, "arena_01");
	EXPECT_EQ(restored[0].gridConfig.width, 3);
	EXPECT_EQ(restored[0].gridConfig.height, 2);
	EXPECT_EQ(restored[0].tiles, maps[0].tiles);

	EXPECT_EQ(restored[1].id, 2);
	EXPECT_EQ(restored[1].name, "arena_02");
	EXPECT_EQ(restored[1].gridConfig.width, 2);
	EXPECT_EQ(restored[1].gridConfig.height, 1);
	EXPECT_EQ(restored[1].tiles, maps[1].tiles);
}

TEST(SimulationMapSerialization, EmptyVectorRoundTrip)
{
	const std::vector<SimulationMap> emptyMaps;

	const std::string wire = serializeMaps(emptyMaps);
	EXPECT_EQ(wire, "[]");

	const std::vector<SimulationMap> restored = deserializeMaps(wire);
	EXPECT_TRUE(restored.empty());
}

TEST(SimulationMapSerialization, MalformedJsonThrowsParseError)
{
	constexpr std::string_view invalidJson = R"([{"id": 1, "name": "broken")";
	EXPECT_THROW((void)deserializeMaps(invalidJson), nlohmann::json::parse_error);
}

TEST(SimulationMapSerialization, NonArrayTopLevelThrowsTypeError)
{
	constexpr std::string_view objectJson = R"({"id": 1, "name": "not_an_array"})";
	EXPECT_THROW((void)deserializeMaps(objectJson), nlohmann::json::type_error);
}

TEST(SimulationMapSerialization, MissingRequiredFieldThrowsOutOfRange)
{
	constexpr std::string_view missingTilesJson = R"([
		{
			"id": 10,
			"name": "missing_tiles",
			"gridConfig": { "width": 2, "height": 2 }
		}
	])";
	EXPECT_THROW((void)deserializeMaps(missingTilesJson), nlohmann::json::out_of_range);
}

TEST(SimulationMapSerialization, NonIntegerTileTypeThrowsTypeError)
{
	constexpr std::string_view stringTileJson = R"([
		{
			"id": 11,
			"name": "bad_tile",
			"gridConfig": { "width": 1, "height": 1 },
			"tiles": ["floor"]
		}
	])";
	EXPECT_THROW((void)deserializeMaps(stringTileJson), nlohmann::json::type_error);
}