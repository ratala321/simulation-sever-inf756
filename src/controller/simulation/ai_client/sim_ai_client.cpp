#include "sim_ai_client.h"

#include "simulation_datatype_serialization_json.h"

#include <asio/cancel_after.hpp>
#include <asio/connect.hpp>
#include <asio/read_until.hpp>
#include <asio/streambuf.hpp>
#include <asio/write.hpp>

#include <nlohmann/json.hpp>

#include <spdlog/spdlog.h>

#include <string>
#include <vector>

namespace SCS
{
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SimulationAiRequest, mapId, mice, objects)
};

bool SCS::SimulationAiClient::connect(const ClientEndpointTCP endpoint) noexcept
{
	try
	{
		asio::connect(socket, endpoint);
		return true;
	}
	catch (...)
	{
		spdlog::warn("Failed to connect to ai server.");
		return false;
	}
}

asio::awaitable<void> SCS::SimulationAiClient::listenToAiServer()
{
	asio::streambuf buffer;

	while (true)
	{
		try
		{
			std::size_t bytes_transferred = co_await asio::async_read_until(socket, buffer, '\n');

			auto data = buffer.data();
			auto begin = asio::buffers_begin(data);
			auto end = asio::buffers_end(data);
			auto newline = std::find(begin, end, '\n');

			std::string jsonAiResponse(begin, newline);

			std::size_t bytes_to_consume =
				static_cast<std::size_t>(std::distance(begin, newline)) +
				(newline != end ? 1 : 0);
			buffer.consume(bytes_to_consume);

			if (jsonAiResponse.empty() || jsonAiResponse == "\r")
			{
				continue;
			}

			auto j = nlohmann::json::parse(jsonAiResponse);
			spdlog::info("received message from ai server:\n{}", j.dump(2));
			waiter.Notify(std::move(j));
		}
		catch (const std::exception& ex)
		{
			spdlog::warn("Error reading sim ai client socket: `{}`", ex.what());
			// TODO SCS-53: optional json
			// TODO SCS-53: try reconnexion to ai server when lost
			waiter.Notify(nlohmann::json{});
			buffer.consume(buffer.size());
		}
	}
}

void SCS::SimulationAiClient::sendAiRequest(std::vector<SimulationAiRequest> toSend)
{
	try
	{
		if (not socket.is_open())
		{
			spdlog::warn("ai client socket is closed.");
			return;
		}

		spdlog::info("Sending ai request to ai server");

		nlohmann::json j = toSend;
		std::string dump = j.dump();
		dump.append("\n");
		asio::write(socket, asio::buffer(dump));

		spdlog::info("Sent ai request to ai server");
	}
	catch (...)
	{
		spdlog::warn("Could not send ai request!");
	}
}
