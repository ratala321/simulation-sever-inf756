#ifndef SCS_GAME_DATA_CLIENT
#define SCS_GAME_DATA_CLIENT

#include <httplib.h>
#include <spdlog/spdlog.h>
#include <nlohmann/json.hpp>

#include <memory>
#include <optional>
#include <string_view>
#include <vector>

namespace SCS
{

class GameDataClient
{
public:
	GameDataClient(const std::string_view host, const int port);
	~GameDataClient() = default;
	GameDataClient(const GameDataClient&) = delete;
	GameDataClient(GameDataClient&&) = default;
	GameDataClient& operator=(const GameDataClient&) = delete;
	GameDataClient& operator=(GameDataClient&&) = default;

	bool connect(const std::string_view host, const int port);
	void close();

	bool isConnected() const noexcept;

	template <class Data>
	std::optional<Data> getData(std::string_view route);

	template <class Data, class DeserializeFunc>
	std::optional<Data> getData(std::string_view route, DeserializeFunc deserialize);

private:
	httplib::Client client;
};

template <class Data, class DeserializeFunc>
std::optional<Data> GameDataClient::getData(std::string_view route, DeserializeFunc deserialize)
{
	using json = nlohmann::json;

	if (not isConnected())
	{
		spdlog::warn("Tried to getData on non connected client");
		return std::nullopt;
	}

	if (auto res = client.Get(route.data())) {
		spdlog::info("Get route {} of data server, response status : `{}`", route, res->status);
		if (res->status == httplib::OK_200)
		{
			try
			{
				return deserialize(res->body);
			}
			catch (const std::exception& ex)
			{
				spdlog::warn("Failed to deserialize data : `{}`", ex.what());
				return std::nullopt;
			}
			catch (...)
			{
				spdlog::warn("Failed to deserialize data.");
				return std::nullopt;
			}
		}
	}
	else
	{
		spdlog::warn("Can't get all data from route `{}`: `{}`", route, httplib::to_string(res.error()));
	}

	return std::nullopt;
}

};

#endif // !SCS_GAME_DATA_CLIENT