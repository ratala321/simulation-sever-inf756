#include "simulation_map_parser.h"

#include <nlohmann/json.hpp>

namespace
{
	SCS::Simulation::GridCoord parseGridCoord(const nlohmann::json& coordinateJson)
	{
		if (!coordinateJson.is_array() || coordinateJson.size() != 2)
		{
			throw std::runtime_error("Expected coordinate pair [x, y] as a 2-element array.");
		}

		return SCS::Simulation::GridCoord{
			.x = coordinateJson[0].get<SCS::Simulation::GridCoord::CoordType>(),
			.y = coordinateJson[1].get<SCS::Simulation::GridCoord::CoordType>()
		};
	}

	SCS::Simulation::GridConfig parseGridConfig(const nlohmann::json& gridConfigJson)
	{
		SCS::Simulation::GridConfig config;

		config.width = gridConfigJson.at("width").get<decltype(SCS::Simulation::GridConfig::width)>();
		config.height = gridConfigJson.at("height").get<decltype(SCS::Simulation::GridConfig::height)>();
		config.tileSize = gridConfigJson.at("tileSize").get<decltype(SCS::Simulation::GridConfig::tileSize)>();

		return config;
	}

	std::array<SCS::Simulation::GridCoord, 2> parseBetweenPosition(const nlohmann::json& j) {
		if (!j.is_array() || j.size() != 2) {
			throw std::runtime_error("Expected 'between' to be an array of two [x, y] pairs.");
		}
		return std::array<SCS::Simulation::GridCoord, 2>{
			parseGridCoord(j.at(0)),
				parseGridCoord(j.at(1))
		};
	}

	void parseMapObjectPosition(const nlohmann::json& objJson, SCS::Simulation::MapObject& obj) {
		const bool hasX = objJson.contains("x") && !objJson.at("x").is_null();
		const bool hasY = objJson.contains("y") && !objJson.at("y").is_null();
		if (hasX && hasY)
		{
			obj.position = SCS::Simulation::GridCoord{
				.x = objJson.at("x").get<int>(),
				.y = objJson.at("y").get<int>()
			};
		}
		else if (objJson.contains("position") && !objJson.at("position").is_null())
		{
			obj.position = parseGridCoord(objJson.at("position"));
		}

		if (objJson.contains("between") && !objJson.at("between").is_null())
		{
			obj.between = parseBetweenPosition(objJson.at("between"));
		}

		if (!obj.position.has_value() && !obj.between.has_value())
		{
			throw std::runtime_error("MapObject '" + obj.id + "' must specify either (x, y)/position or between.");
		}
	}

	SCS::Simulation::MapObject parseMapObject(const nlohmann::json& objJson) {
		SCS::Simulation::MapObject obj;

		obj.id = objJson.at("id").get<decltype(SCS::Simulation::MapObject::id)>();

		obj.type = static_cast<SCS::Simulation::ObjectType>(
			objJson.at("type").get<std::underlying_type_t<SCS::Simulation::ObjectType>>()
		);

		parseMapObjectPosition(objJson, obj);

		obj.blocksMovement = objJson.value("blocksMovement", false);
		obj.blocksSight = objJson.value("blocksSight", false);
		obj.interactable = objJson.value("interactable", false);

		if (objJson.contains("state") && objJson.at("state").is_object()) {
			obj.state = objJson.at("state");
		}
		else {
			obj.state = nlohmann::json::object();
		}

		return obj;
	}

	void parseTiles(const nlohmann::json_abi_v3_12_0::json& tilesJson, SCS::Simulation::SimulationMap& map)
	{
		const auto expectedHeight = static_cast<std::size_t>(map.grid.height);
		const auto expectedWidth = static_cast<std::size_t>(map.grid.width);

		if (!tilesJson.is_array() || tilesJson.size() != expectedHeight)
		{
			throw std::runtime_error("Expected 'tiles' row count to match grid height.");
		}

		map.tiles.assign(expectedHeight, std::vector<int>(expectedWidth, 0));
		for (std::size_t row = 0; row < expectedHeight; ++row)
		{
			const auto& rowJson = tilesJson.at(row);
			if (!rowJson.is_array() || rowJson.size() != expectedWidth)
			{
				throw std::runtime_error("Expected each 'tiles' row length to match grid width.");
			}

			for (std::size_t col = 0; col < expectedWidth; ++col)
			{
				map.tiles[row][col] = rowJson.at(col).get<int>();
			}
		}
	}
}

namespace SCS::Simulation
{
	std::vector<SimulationMap> parseSimulationMaps(const nlohmann::json& mapsJson)
	{
		if (not mapsJson.is_array())
		{
			throw std::runtime_error("Expected JSON array of maps");
		}

		std::vector<SimulationMap> maps;
		maps.reserve(mapsJson.size());

		for (const auto& entry : mapsJson)
		{
			maps.push_back(parseSimulationMap(entry));
		}

		return maps;
	}

	SimulationMap parseSimulationMap(const nlohmann::json& mapJson)
	{
		SimulationMap map;
		map.mapId = mapJson.at("mapId").get<std::string>();
		map.name = mapJson.at("name").get<std::string>();
		map.grid = parseGridConfig(mapJson.at("gridConfig"));

		const auto& tilesJson = mapJson.at("tiles");
		parseTiles(tilesJson, map);

		if (mapJson.contains("objects") && !mapJson.at("objects").is_null()) {
			if (!mapJson.at("objects").is_array()) {
				throw std::runtime_error("Expected 'objects' to be an array.");
			}
			map.objects.reserve(mapJson.at("objects").size());
			for (const auto& objJson : mapJson.at("objects")) {
				map.objects.push_back(parseMapObject(objJson));
			}
		}

		return map;
	}
};
