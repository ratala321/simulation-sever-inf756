#ifndef SCS_RPC_START_SIM_CONFIG
#define SCS_RPC_START_SIM_CONFIG

#include "simulation_definitions.h"

#include <cstdint>

namespace SCS
{
	struct StartSimulationConfig
	{
		MapId mapId;
		RulesetId rulesetId;
	};
}

#endif // !SCS_RPC_START_SIM_CONFIG