#ifndef SCS_SIMULATION_AI_REQUEST
#define SCS_SIMULATION_AI_REQUEST

#include "simulation_definitions.h"
#include "mouse.h"
#include "world_object.h"

#include <vector>

namespace SCS
{

struct SimulationAiRequest
{
	MapId mapId;
	std::vector<SCS::Mouse> mice;
	std::vector<SCS::WorldObject> objects;
};

};

#endif // !SCS_SIMULATION_AI_REQUEST
