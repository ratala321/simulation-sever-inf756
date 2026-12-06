#include "sim_response_processor.h"

#include "rpc_message_buffer.h"
#include "rpc_serialize.h"
#include "start_simulation_config.h"

#include <asio/buffer.hpp>
#include <asio/co_spawn.hpp>
#include <asio/write.hpp>
#include <asio/cancel_after.hpp>

#include <spdlog/spdlog.h>

#include <optional>

asio::awaitable<void> SCS::RPC::Processor::processRpcMessage(
	std::shared_ptr<SCS::SocketOwner> client,
	const SCS::ClientIdType clientId,
	SCS::SocketTCP& socket,
	const SCS::RPC::SimulationResponse& toProcess)
{
	// TODO SCS-49
	spdlog::info("Sending SimulationResponse to client session `{}`", clientId);

	SCS::RPC::WriteBuffer buffer = SCS::RPC::serialize(toProcess);

	co_await asio::async_write(socket, asio::buffer(buffer), asio::cancel_after(std::chrono::seconds(5)));

	spdlog::info("Sent SimulationResponse to client session `{}`", clientId);
	co_return;
}
