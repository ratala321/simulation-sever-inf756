#ifndef SCS_SIMULATION_SYSTEMS_MOUSE_MOVE_SYSTEM
#define SCS_SIMULATION_SYSTEMS_MOUSE_MOVE_SYSTEM

#include "mouse.h"
#include "position2d.h"
#include "sim_ai_response.h"
#include "simulation_map.h"
#include "tile_type.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>

namespace SCS
{

struct MouseMoveSystem
{
	static void operator()(const Simulation::SimulationMap& map, Mouse& mouse, const Decision& decision)
	{
		if (!mouse.state.alive || decision.mouseId != mouse.id)
		{
			return;
		}

		const int32_t width = map.gridConfig.width;
		const int32_t height = map.gridConfig.height;

		if (width <= 0 || height <= 0)
		{
			return;
		}

		for (const auto& action : decision.actions)
		{
			const auto* move = std::get_if<MoveAction>(&action);
			if (move == nullptr)
			{
				continue;
			}

			const int32_t targetX = move->position.x;
			const int32_t targetY = move->position.y;

			if (targetX < 0 || targetY < 0 || targetX >= width || targetY >= height)
			{
				continue;
			}

			const std::size_t idx =
				static_cast<std::size_t>(targetY) * static_cast<std::size_t>(width) +
				static_cast<std::size_t>(targetX);

			if (idx >= map.tiles.size())
			{
				continue;
			}

			const Simulation::TileType tile = map.tiles[idx];
			if (tile == Simulation::TileType::wall)
			{
				continue;
			}

			mouse.position = Position{ targetX, targetY };

			if (tile == Simulation::TileType::exit)
			{
				if (!mouse.contextualState.has_value())
				{
					mouse.contextualState = ContextualState{};
				}
				mouse.contextualState->foundExit = true;
			}
		}
	}
};

};

#endif // !SCS_SIMULATION_SYSTEMS_MOUSE_MOVE_SYSTEM