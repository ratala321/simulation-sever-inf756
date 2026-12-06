#ifndef SCS_SIM_AI_CLIENT
#define SCS_SIM_AI_CLIENT

#include "sim_ai_request.h"
#include "sim_ai_waiter.h"

#include "network_definitions.h"

#include <asio/awaitable.hpp>
#include <asio/io_context.hpp>
#include <asio/ip/tcp.hpp>

#include <vector>
#include <optional>

namespace SCS
{

class SimulationAiClient
{
public:
	SimulationAiClient(asio::io_context& context)
		: socket{ context }
	{}

	// returns true if connexion succeeded.
	bool connect(const ClientEndpointTCP endpoint) noexcept;

	asio::awaitable<void> listenToAiServer();

	void sendAiRequest(std::vector<SimulationAiRequest> toSend);

public:
	SCS::AiResponseWaiter waiter;

private:
	SCS::SocketTCP socket;
};

class SimulationAiClientInstance
{
	SimulationAiClientInstance() = default;
public:
	SimulationAiClientInstance(const SimulationAiClientInstance&) = delete;
	SimulationAiClientInstance& operator=(const SimulationAiClientInstance&) = delete;
	SimulationAiClientInstance(SimulationAiClientInstance&&) = delete;
	SimulationAiClientInstance& operator=(SimulationAiClientInstance&&) = delete;

	static SimulationAiClientInstance& get()
	{
		static SimulationAiClientInstance instance;

		return instance;
	}

public:
	std::optional<SimulationAiClient> client;
};

};

#endif // !SCS_SIM_AI_CLIENT
