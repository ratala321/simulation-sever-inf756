#ifndef SCS_MSG_PROCESSOR_SIM_RESPONSE
#define SCS_MSG_PROCESSOR_SIM_RESPONSE

#include "client_id.h"
#include "network_definitions.h"
#include "socket_owner.h"
#include "rpc_message_body.h"

#include <asio/awaitable.hpp>

#include <memory>

namespace SCS::RPC::Processor
{
	asio::awaitable<void> processRpcMessage(
		std::shared_ptr<SCS::SocketOwner> client,
		const SCS::ClientIdType clientId,
		SCS::SocketTCP& socket,
		const SCS::RPC::SimulationResponse& toProcess
	);
};

#endif // !SCS_MSG_PROCESSOR_SIM_RESPONSE