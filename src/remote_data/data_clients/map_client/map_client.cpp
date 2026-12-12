#include "map_client.h"

#include "map_serialization.h"

#include <httplib.h>
#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

namespace SCS
{

struct MapClient::Impl
{
	static constexpr int mapServerPort = 5000;

	Impl(const std::string_view host, const int port) : client{ host.data(), port}
	{}

	httplib::Client client;
};

MapClient::MapClient() = default;

MapClient::MapClient( const std::string_view host, const int port)
	: pimpl{ std::make_unique<Impl>(host, port) }
{
}

MapClient::~MapClient() = default;

MapClient::MapClient(MapClient&&) = default;

MapClient& MapClient::operator=(MapClient&&) = default;

void MapClient::start(const std::string_view host, const int port)
{
	pimpl = std::make_unique<MapClient::Impl>(host, port);

	if (!pimpl || not pimpl->client.is_valid())
	{
		throw failed_to_start_client{};
	}
}

void MapClient::close()
{
	pimpl = nullptr;
}

bool MapClient::isStarted() const noexcept
{
	return pimpl != nullptr;
}

std::optional<MapBucket::Maps> MapClient::getAllMaps()
{
	using json = nlohmann::json;

	if (not pimpl)
	{
		throw client_is_not_started{};
	}

	if (auto res = pimpl->client.Get("/")) {
		spdlog::info("Get route `/` of map server, response status : `{}`", res->status);
		if (res->status == httplib::OK_200)
		{
			try
			{
				return SCS::Simulation::deserializeMaps(res->body);
			}
			catch (const std::exception& ex)
			{
				spdlog::warn("Failed to deserializeMaps : `{}`", ex.what());
				return std::nullopt;
			}
			catch (...)
			{
				spdlog::warn("Failed to deserializeMaps.");
				return std::nullopt;
			}
		}
	}
	else
	{
		spdlog::warn("Can't get all maps: `{}`", httplib::to_string(res.error()));
	}

	return std::nullopt;
}

};
