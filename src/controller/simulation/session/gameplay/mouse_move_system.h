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

		const int32_t rows = map.gridConfig.height; // m rows (i changes down)
		const int32_t cols = map.gridConfig.width;  // n columns (j changes right)

		if (rows <= 0 || cols <= 0)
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

			const int32_t targetX = move->position.x; // row [0, height)
			const int32_t targetY = move->position.y; // col [0, width)

			if (targetX < 0 || targetY < 0 || targetX >= rows || targetY >= cols)
			{
				continue;
			}

			const std::size_t idx =
				static_cast<std::size_t>(targetX) * static_cast<std::size_t>(cols) +
				static_cast<std::size_t>(targetY);

			if (idx >= map.tiles.size())
			{
				continue;
			}

			const Simulation::TileType tile = map.tiles[idx];
			if (tile == Simulation::TileType::wall)
			{
				continue;
			}

			const int32_t dx = targetX - mouse.position.x; // row delta (down > 0, up < 0)
			const int32_t dy = targetY - mouse.position.y; // col delta (right > 0, left < 0)

			if (dx != 0 || dy != 0)
			{
				if (std::abs(dx) >= std::abs(dy))
				{
					mouse.orientation = (dx > 0) ? Orientation::down : Orientation::up;
				}
				else
				{
					mouse.orientation = (dy > 0) ? Orientation::right : Orientation::left;
				}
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