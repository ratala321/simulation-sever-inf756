#ifndef SCS_SIMULATION_MAP
#define SCS_SIMULATION_MAP

#include "simulation_grid.h"
#include "simulation_object_type.h"

#include <array>
#include <cstdint>
#include <compare>
#include <optional>
#include <string>

namespace SCS::Simulation
{

struct MapObject
{
	std::string id;
	ObjectType type;

	std::optional<GridCoord> position;
	std::optional<std::array<GridCoord, 2>> between;

	bool blocksMovement = false;
	bool blocksSight = false;
	bool interactable = false;
	nlohmann::json state = nlohmann::json::object();

	bool isEdgeObject() const noexcept {
		return between.has_value();
	}

	bool operator==(const MapObject&) const = default;
};

struct SimulationMap
{
	std::string mapId;
	std::string name;
	GridConfig grid;
	// Indexed as floor[y][x] -> [row][col]
	std::vector<std::vector<int>> tiles;
	std::vector<MapObject> objects;

	bool isValidTile(int tx, int ty) const noexcept {
		if (tx < 0 || tx >= grid.width || ty < 0 || ty >= grid.height) {
			return false;
		}
		const auto uy = static_cast<std::size_t>(ty);
		const auto ux = static_cast<std::size_t>(tx);
		if (uy >= tiles.size() || ux >= tiles[uy].size()) {
			return false;
		}
		return tiles[uy][ux] == 1;
	}
};

};

#endif // !SCS_SIMULATION_MAP
