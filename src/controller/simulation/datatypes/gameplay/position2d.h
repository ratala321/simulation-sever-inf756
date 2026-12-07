#ifndef SCS_SIMULATION_GAMEPLAY_POSITION_2D
#define SCS_SIMULATION_GAMEPLAY_POSITION_2D

#include <cstdint>

namespace SCS
{

struct Position
{
	int32_t x;
	int32_t y;
};

enum class Orientation : int32_t
{
    up = 0,
    right = 1,
    down = 2,
    left = 3
};

};

#endif // !SCS_SIMULATION_GAMEPLAY_POSITION_2D
