#include "src/controller/controller.h"
#include "map_client.h"

#include <asio/awaitable.hpp>
#include <asio/co_spawn.hpp>
#include <asio/detached.hpp>
#include <asio/io_context.hpp>
#include <asio/ip/tcp.hpp>
#include <asio/signal_set.hpp>

#include <spdlog/spdlog.h>

#include <iostream>
#include <cstdint>
#include <string>

namespace
{
struct client_failed_to_start {};
void startDataClients();
void startController(int argc, char* argv[]);
}

int run(int argc, char* argv[])
{
	using namespace asio::ip;

	try
	{
		// TODO SCS-45: use default map, otherwise it makes the integration test crash
		startDataClients();
	}
	catch (...)
	{
		spdlog::error("Failed to start a data client.");
	}

	startController(argc, argv);

	return 0;
}

namespace
{

void startDataClients()
{
	constexpr int maxTry = 10;

	auto& client = SCS::MapClient::get();

	for (int ntry = 0; ntry < 10; ++ntry)
	{
		client.start();
		if (client.isStarted()) { break; }
	}

	if (not client.isStarted())
	{
		spdlog::error("Failed to start map client.");
		throw client_failed_to_start{};
	}

	std::optional<std::vector<SCS::Simulation::SimulationMap>> maps;
	for (int ntry = 0; ntry < 10; ++ntry)
	{
		maps = client.getAllMaps();
		if (maps) { break; }
	}

	if (not maps)
	{
		spdlog::error("Could not get maps from map client.");
		throw client_failed_to_start{};
	}

	auto& bucket = SCS::MapBucket::get();
	bucket.storeMaps(std::move(*maps));

	client.close();
}

void startController(int argc, char* argv[])
{
	asio::io_context ioMainContext;

	SCS::Controller& controller = SCS::Controller::start(SCS::ControllerInitParams{ argc, argv, ioMainContext });

	asio::co_spawn(
		ioMainContext,
		controller.start(),
		asio::detached
	);

	asio::signal_set signals(ioMainContext, SIGINT, SIGTERM);
	signals.async_wait([&](auto, auto) { ioMainContext.stop(); });

	ioMainContext.run();
}

}
