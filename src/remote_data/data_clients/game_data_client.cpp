#include "game_data_client.h"

#include <spdlog/spdlog.h>

namespace SCS
{

GameDataClient::GameDataClient( const std::string_view host, const int port)
	: client{ host.data(), port }
{
}

void GameDataClient::start(const std::string_view host, const int port)
{
	client = httplib::Client{ host.data(), port };

	if (client.is_valid())
	{
		throw failed_to_start_client{};
	}
}

void GameDataClient::close()
{
	client.stop();
}

bool GameDataClient::isStarted() const noexcept
{
	return client.is_valid();
}

};
