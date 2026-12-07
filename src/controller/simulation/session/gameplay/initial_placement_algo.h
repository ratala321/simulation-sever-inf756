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
	static constexpr std::array<Orientation, 4> orientations = {
		Orientation::up,
		Orientation::right,
		Orientation::down,
		Orientation::left,
	};
	std::uniform_int_distribution<std::size_t> orientationDist(0, orientations.size() - 1);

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

    inline bool isWalkableTile(const Simulation::SimulationMap& map, int32_t x, int32_t y) noexcept
    {
        const int32_t width = map.gridConfig.width;
        const int32_t height = map.gridConfig.height;
        if (x < 0 || y < 0 || x >= width || y >= height)
        {
            return false;
        }

        const std::size_t idx =
            static_cast<std::size_t>(y) * static_cast<std::size_t>(width) +
            static_cast<std::size_t>(x);

        if (idx >= map.tiles.size())
        {
            return false;
        }

        // Walkable on floor (and exit if allowed; walls are excluded)
        return map.tiles[idx] == Simulation::TileType::floor;
    }

    inline void placeMiceAndCheese(
        const Simulation::SimulationMap& map,
        std::vector<Mouse>& mice,
        std::vector<WorldObject>& worldObjects,
        std::uint64_t seed = std::random_device{}(),
        bool allowCheeseOnMouse = false)
    {
        std::vector<Position> availableTiles;
        const std::size_t totalTiles =
            static_cast<std::size_t>(map.gridConfig.width) *
            static_cast<std::size_t>(map.gridConfig.height);
        availableTiles.reserve(totalTiles);

        for (int32_t y = 0; y < map.gridConfig.height; ++y)
        {
            for (int32_t x = 0; x < map.gridConfig.width; ++x)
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

        std::unordered_set<Position, PositionHash> occupiedByMice;
        occupiedByMice.reserve(mice.size());

        std::size_t cursor = 0;

        for (auto& mouse : mice)
        {
            Position pos = availableTiles[cursor++];
            mouse.position = pos;

            mouse.orientation = orientations[orientationDist(rng)];

            occupiedByMice.insert(pos);
        }

        if (allowCheeseOnMouse)
        {
            std::vector<Position> cheesePool = availableTiles;
            std::shuffle(cheesePool.begin(), cheesePool.end(), rng);

            std::size_t cheeseIdx = 0;
            for (auto& obj : worldObjects)
            {
                if (obj.type == WorldObjectType::Cheese)
                {
                    obj.position = cheesePool[cheeseIdx++];
                }
            }
        }
        else
        {
            for (auto& obj : worldObjects)
            {
                if (obj.type != WorldObjectType::Cheese)
                {
                    continue;
                }

                while (cursor < availableTiles.size() && occupiedByMice.contains(availableTiles[cursor]))
                {
                    ++cursor;
                }

                if (cursor >= availableTiles.size())
                {
                    throw std::runtime_error("No free tiles remaining for cheese placement.");
                }

                obj.position = availableTiles[cursor++];
            }
        }
    }

} // namespace SCS