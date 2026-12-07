#include "mouse.h"
#include "position2d.h"
#include "simulation_map.h"
#include "tile_type.h"
#include "world_object.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <unordered_set>
#include <vector>

namespace SCS
{

inline constexpr std::array<Orientation, 4> orientations = {
		Orientation::up,
		Orientation::right,
		Orientation::down,
		Orientation::left,
};
inline std::uniform_int_distribution<std::size_t> orientationDist(0, orientations.size() - 1);

struct PositionHash
{
	std::size_t operator()(const Position& p) const noexcept
	{
		const std::uint64_t ux = static_cast<std::uint32_t>(p.x);
		const std::uint64_t uy = static_cast<std::uint32_t>(p.y);
		const std::uint64_t combined = (ux << 32) ^ uy;
		return std::hash<std::uint64_t>{}(combined);
	}
};

inline bool operator==(const Position& lhs, const Position& rhs) noexcept
{
	return lhs.x == rhs.x && lhs.y == rhs.y;
}

inline int32_t manhattanDistance(const Position& a, const Position& b) noexcept
{
	return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

// x = row [0, height), y = column [0, width)
inline bool isWalkableTile(const Simulation::SimulationMap& map, int32_t x, int32_t y) noexcept
{
	const int32_t rows = map.gridConfig.height;
	const int32_t cols = map.gridConfig.width;
	if (x < 0 || y < 0 || x >= rows || y >= cols)
	{
		return false;
	}

	const std::size_t idx =
		static_cast<std::size_t>(x) * static_cast<std::size_t>(cols) +
		static_cast<std::size_t>(y);

	if (idx >= map.tiles.size())
	{
		return false;
	}

	return map.tiles[idx] == Simulation::TileType::floor;
}

inline bool isFarEnoughFromMice(
	const Position& candidate,
	const std::vector<Mouse>& mice,
	int32_t minDistance) noexcept
{
	for (const auto& mouse : mice)
	{
		if (manhattanDistance(candidate, mouse.position) < minDistance)
		{
			return false;
		}
	}
	return true;
}

inline void placeMiceAndCheese(
	const Simulation::SimulationMap& map,
	std::vector<Mouse>& mice,
	std::vector<WorldObject>& worldObjects,
	std::uint64_t seed = std::random_device{}(),
	bool allowCheeseOnMouse = false,
	int32_t minDistanceFromMice = 3)
{
	std::vector<Position> availableTiles;
	const std::size_t totalTiles =
		static_cast<std::size_t>(map.gridConfig.height) *
		static_cast<std::size_t>(map.gridConfig.width);
	availableTiles.reserve(totalTiles);

	// Outer loop over rows (x), inner loop over columns (y)
	for (int32_t x = 0; x < map.gridConfig.height; ++x)
	{
		for (int32_t y = 0; y < map.gridConfig.width; ++y)
		{
			if (isWalkableTile(map, x, y))
			{
				availableTiles.push_back(Position{ x, y });
			}
		}
	}

	std::size_t cheeseCount = 0;
	for (const auto& obj : worldObjects)
	{
		if (obj.type == WorldObjectType::Cheese)
		{
			++cheeseCount;
		}
	}

	const std::size_t needed = allowCheeseOnMouse
		? std::max(mice.size(), cheeseCount)
		: mice.size() + cheeseCount;

	if (availableTiles.size() < needed)
	{
		throw std::runtime_error("Not enough available walkable tiles to place all mice and cheese.");
	}

	std::mt19937_64 rng(seed);
	std::shuffle(availableTiles.begin(), availableTiles.end(), rng);

	std::unordered_set<Position, PositionHash> occupiedTiles;
	occupiedTiles.reserve(mice.size() + cheeseCount);

	std::size_t cursor = 0;

	for (auto& mouse : mice)
	{
		Position pos = availableTiles[cursor++];
		mouse.position = pos;
		mouse.orientation = orientations[orientationDist(rng)];
		occupiedTiles.insert(pos);
	}

	std::vector<WorldObject*> unplacedCheese;
	unplacedCheese.reserve(cheeseCount);

	for (auto& obj : worldObjects)
	{
		if (obj.type != WorldObjectType::Cheese)
		{
			continue;
		}

		auto match = std::find_if(
			availableTiles.begin(),
			availableTiles.end(),
			[&](const Position& pos) {
				if (!allowCheeseOnMouse && occupiedTiles.contains(pos))
				{
					return false;
				}
				return isFarEnoughFromMice(pos, mice, minDistanceFromMice);
			});

		if (match != availableTiles.end())
		{
			obj.position = *match;
			occupiedTiles.insert(*match);
		}
		else
		{
			unplacedCheese.push_back(&obj);
		}
	}

	for (WorldObject* obj : unplacedCheese)
	{
		auto fallback = std::find_if(
			availableTiles.begin(),
			availableTiles.end(),
			[&](const Position& pos) {
				return allowCheeseOnMouse || !occupiedTiles.contains(pos);
			});

		if (fallback == availableTiles.end())
		{
			throw std::runtime_error("No free tiles remaining for cheese placement.");
		}

		obj->position = *fallback;
		occupiedTiles.insert(*fallback);
	}
}

};