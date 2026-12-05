#ifndef SCS_RPC_START_SIM_CONFIG
#define SCS_RPC_START_SIM_CONFIG

#include <cstdint>

namespace SCS::RPC
{
	struct StartSimulationConfig
	{
		int32_t mapId;
		int32_t rulesetId;
	};
}

#endif // !SCS_RPC_START_SIM_CONFIG