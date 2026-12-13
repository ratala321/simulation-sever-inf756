#include "src/controller/controller.h"

#include "map_client.h"
#include "sim_ai_client.h"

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

struct FetchParameters
{
	FetchParameters(std::string_view dataTypeName, std::string_view host, int port)
		: dataTypeName{ dataTypeName }, host{ host }, port{ port }
	{}

	std::string_view dataTypeName;
	std::string_view host;
	int port;
};

void startDataClients();
void startController(int argc, char* argv[]);

template <class FetchFunc, class DefaultFunc>
void fetchOrUseDefault(uint8_t maxTry, FetchFunc fetch, DefaultFunc useDefault, const FetchParameters fp);

template<class B>
void fetchDataInBucket(const uint8_t maxTry, const std::string_view host, const int port);
void useDefaultMaps();
}

int run(int argc, char* argv[])
{
	using namespace asio::ip;

	try
	{
		startDataClients();
	}
	catch (...)
	{
		spdlog::error("Failed to start a data client.");
	}

	startController(argc, argv);
	// TODO SCS-51: run a SimulationAIClient into its own context ? or reuse main.
	//		based yourself on MockupClient in the tests !

	return 0;
}

namespace
{

void startDataClients()
{
	constexpr uint8_t maxTry = 10;

	fetchOrUseDefault(maxTry, fetchDataInBucket<SCS::SimMapBucket>, useDefaultMaps, { "maps", "127.0.0.1", 5000 });
}

void startController(int argc, char* argv[])
{
	asio::io_context ioMainContext;

	SCS::SimulationAiClientInstance& aiClientHolder = SCS::SimulationAiClientInstance::get();
	
	try
	{
		aiClientHolder.client = SCS::SimulationAiClient{ ioMainContext };
		SCS::ResolverTCP resolver{ ioMainContext };
		aiClientHolder.client->connect({resolver.resolve("127.0.0.1", "5013")});
		asio::co_spawn(
			ioMainContext,
			aiClientHolder.client->listenToAiServer(),
			asio::detached
		);
	}
	catch (...)
	{
		spdlog::error("Failed to listen to simulation ai server.");
		throw;
	}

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

template <class FetchFunc, class DefaultFunc>
void fetchOrUseDefault(uint8_t maxTry, FetchFunc fetch, DefaultFunc useDefault, const FetchParameters fp)
{
	try
	{
		fetch(maxTry, fp.host, fp.port);
		return;
	}
	catch (client_failed_to_start&)
	{
	}
	catch (...)
	{
		spdlog::error("Unknow error when trying to fetch {} in dataBucket.", fp.dataTypeName);
	}

	spdlog::warn("Couldn't fetch {}, thus using default values.", fp.dataTypeName);

	useDefault();
}

template<class B>
void fetchDataInBucket(const uint8_t maxTry, const std::string_view host, const int port)
{
	using GDC = typename B::GameDataContainer;

	auto client = SCS::GameDataClient{ host, port };

	for (auto ntry = 0; ntry < maxTry; ++ntry)
	{
		client.start(host, port);
		if (client.isStarted()) { break; }
	}

	if (not client.isStarted())
	{
		spdlog::error("Failed to start client.");
		throw client_failed_to_start{};
	}

	std::optional<GDC> gameDataContainer;
	for (int ntry = 0; ntry < 10; ++ntry)
	{
		gameDataContainer = client.getData<GDC>();
		if (gameDataContainer) { break; }
	}

	if (not gameDataContainer)
	{
		spdlog::error("Could not get data from client.");
		throw client_failed_to_start{};
	}

	auto& bucketSingleton = B::get();
	bucketSingleton.storeBucket(std::move(*gameDataContainer));
}

void useDefaultMaps()
{
	// TODO SCS-45: use default map, otherwise it makes the integration test crash
}

}
