#include "controller.h"

#include <asio/use_awaitable.hpp>

#include <spdlog/spdlog.h>

#include <algorithm>

asio::ip::port_type SCS::ControllerInitParams::evaluatePortNumber(const int argc, char* argv[]) const
{
	if (argc == 1)
	{
		spdlog::info("Port 80 will be used by default.\n If you want to specify a particular port, call the program with an argument.\n\t`simulation_server.exe 201` use 201 as a port number.");
		return 80;
	}

	return std::stoi(argv[1]);
}

SCS::Controller::Controller(const ControllerInitParams init)
	: SCS::ClientSessionOwner(this), acceptor{ init.ioContext, init.endpoint }
{
}

asio::awaitable<void> SCS::Controller::start()
{
	while (true)
	{
		asio::ip::tcp::socket newClientConnexion = co_await acceptor.async_accept(asio::use_awaitable);
		std::scoped_lock _(usingActiveClientSessions);
		asio::ip::tcp::no_delay option(true);
		newClientConnexion.set_option(option);

		auto session = std::make_shared<ClientSession>(std::move(newClientConnexion));
		session->onConnexionLost.connect(*this, [this](const SCS::ClientIdType clientId) { callback_onClientLostConnexion(clientId); });
		session->start();
		session->listen();
		activeClientSessions[session->getClientId()] = std::move(session);
	}
}

std::shared_ptr<SCS::SimResponseSink> SCS::Controller::getClientSession(const SCS::ClientIdType clientId)
{
	std::scoped_lock _(usingActiveClientSessions);

	if (auto it = activeClientSessions.find(clientId); it != std::end(activeClientSessions))
	{
		return it->second;
	}
	else
	{
		return nullptr;
	}
}

void SCS::Controller::callback_onClientLostConnexion(const SCS::ClientIdType idOfLost)
{
	std::scoped_lock _(usingActiveClientSessions);

	spdlog::info("Lost connexion of client `{}`", idOfLost);

	std::erase_if(activeClientSessions, [idOfLost](const auto& activeSession) { return activeSession.second->getClientId() == idOfLost;});
}
