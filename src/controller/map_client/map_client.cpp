#include "map_client.h"

#include "simulation_map_parser.h"

#include <httplib.h>
#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

namespace SCS
{

struct MapClient::Impl
{
	static constexpr int mapServerPort = 5000;

	Impl() : client{ "127.0.0.1", 5000}
	{}

	httplib::Client client;
};

MapClient::MapClient() : pimpl{ std::make_unique<MapClient::Impl>() }
{
	if (!pimpl || !pimpl->client.is_valid())
	{
		throw failed_to_start_client{};
	}
}

MapClient::~MapClient()
{}

std::optional<std::vector<Simulation::SimulationMap>> MapClient::getAllMaps()
{
	using json = nlohmann::json;

	if (auto res = pimpl->client.Get("/")) {
		spdlog::info("Get route `/` of map server, response status : `{}`", res->status);
		if (res->status == httplib::OK_200)
		{
			auto mapsJson = json::parse(res->body);
			return SCS::Simulation::parseSimulationMaps(mapsJson);
		}
	}
	else
	{
		spdlog::warn("Can't get all maps: `{}`", httplib::to_string(res.error()));
	}

	return std::nullopt;
}

};
