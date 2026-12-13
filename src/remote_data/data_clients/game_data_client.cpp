#include "game_data_client.h"

namespace SCS
{

GameDataClient::GameDataClient( const std::string_view host, const int port)
	: client{ host.data(), port }
{
}

bool GameDataClient::connect(const std::string_view host, const int port)
{
	client = httplib::Client{ host.data(), port };

	return isConnected();
}

void GameDataClient::close()
{
	client.stop();
}

bool GameDataClient::isConnected() const noexcept
{
	return client.is_valid();
}

};
