#include "map_client.h"

#include "map_serialization.h"

#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

namespace SCS
{

template <>
std::optional<SimMapBucket::GameDataContainer> GameDataClient::getData<SimMapBucket::GameDataContainer>()
{
	using json = nlohmann::json;

	if (isStarted())
	{
		throw client_is_not_started{};
	}

	if (auto res = client.Get("/")) {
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
