#ifndef SCS_SIMULATION_GRID
#define SCS_SIMULATION_GRID

#include <cstdint>
#include <compare>

namespace SCS::Simulation
{

struct GridCoord
{
	using CoordType = int32_t;

	CoordType x;
	CoordType y;

	auto operator<=>(const GridCoord&) const = default;
};

struct GridConfig
{
	uint32_t width;
	uint32_t height;
	uint32_t tileSize;

	auto operator<=>(const GridConfig&) const = default;
};

};

#endif // !SCS_SIMULATION_GRID
