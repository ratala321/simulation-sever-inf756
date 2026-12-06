#ifndef SCS_RPC_RESPONSE_BODY
#define SCS_RPC_RESPONSE_BODY

#include "rpc_message_type.h"
#include "client_id.h"

#include "simulation_definitions.h"
#include "world_object.h"
#include "mouse.h"

#include <cstdint>

namespace SCS::RPC
{
	template<RpcMessageType T>
	struct MessageResponseBody;

	template<>
	struct MessageResponseBody<RpcMessageType::startSimulation>
	{
		SCS::SimulationId simulationId;
		// network format of boolean. 1 (true) means start simulation had no error. 0 (false) means simulation wasn't able to start.
		uint8_t isStarted;
	};
	using StartSimulationResponseBody = MessageResponseBody<RpcMessageType::startSimulation>;

	struct SimulationTickResponse
	{
		MapId mapId;
		std::vector<SCS::Mouse> mice;
		std::vector<SCS::WorldObject> objects;
	};

	using SimulationResponse = SimulationTickResponse;
};

#endif // !SCS_RPC_RESPONSE_BODY
