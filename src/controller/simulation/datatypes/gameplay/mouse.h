#ifndef SCS_SIMULATION_GAMEPLAY_MOUSE
#define SCS_SIMULATION_GAMEPLAY_MOUSE

#include "position2d.h"

#include <atomic>
#include <optional>

namespace SCS
{

enum class AiAlgorithm : int32_t
{
	random = 0,
	rightWall = 1,
};

struct MouseState
{
	int32_t hunger = 100;
	int32_t sanity = 100;
	bool alive = true;
};

struct ContextualState
{
	std::optional<bool> fight;
	bool foundExit = false;
};

struct Mouse
{
	constinit static inline std::atomic<int32_t> nextMouseId{ 0 };
	int32_t id = nextMouseId++;
	MouseState state;
	Position position;
	Orientation orientation;
	std::optional<ContextualState> contextualState;
	AiAlgorithm aiAlgorithm = AiAlgorithm::rightWall;
};

};

#endif // !SCS_SIMULATION_GAMEPLAY_MOUSE