#ifndef SCS_SIMULATION_SYSTEMS_MOUSE_INTERACT_SYSTEM
#define SCS_SIMULATION_SYSTEMS_MOUSE_INTERACT_SYSTEM

#include "mouse.h"
#include "sim_ai_response.h"
#include "world_object.h"
#include "ruleset.h"

#include <algorithm>
#include <cstdint>
#include <variant>
#include <vector>

namespace SCS
{

struct MouseInteractSystem
{
	static void operator()(Mouse& mouse, const Decision& decision, std::vector<WorldObject>& worldObjects, const Simulation::SortedObjectRules& rules)
	{
		if (!mouse.state.alive || decision.mouseId != mouse.id)
		{
			return;
		}

		for (const auto& action : decision.actions)
		{
			const auto* interact = std::get_if<InteractAction>(&action);
			if (interact == nullptr)
			{
				continue;
			}

			auto it = std::find_if(
				worldObjects.begin(),
				worldObjects.end(),
				[interact](const WorldObject& obj) {
					return obj.id == interact->objectId;
				});

			if (it == worldObjects.end())
			{
				continue;
			}

			switch (it->type)
			{
			case WorldObjectType::Cheese:
			{
				const Simulation::CheeseRules& cr = std::get<Simulation::CheeseRules>(
					rules[static_cast<size_t>(WorldObjectType::Cheese)]
				);

				ConsumeCheese(mouse, worldObjects, it, cr.hunger);
				break;
			}
			default:
				break;
			}
		}
	}

private:
	static void ConsumeCheese(
		Mouse& mouse,
		std::vector<WorldObject>& worldObjects,
		std::vector<WorldObject>::iterator cheeseIt,
		const int32_t hunger
	)
	{
		mouse.state.hunger += hunger;
		worldObjects.erase(cheeseIt);
	}
};

} // namespace SCS::Simulation

#endif // !SCS_SIMULATION_SYSTEMS_MOUSE_INTERACT_SYSTEM