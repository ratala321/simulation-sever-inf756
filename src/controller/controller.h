#ifndef SCS_CONTROLLER
#define SCS_CONTROLLER

#include "client_session.h"
#include "client_session_owner.h"

#include <asio/awaitable.hpp>
#include <asio/io_context.hpp>
#include <asio/ip/tcp.hpp>

#include <cstdint>
#include <memory>

namespace SCS
{

struct ControllerInitParams
{
	ControllerInitParams(const int argc, char* argv[], asio::io_context& ioContext)
		: endpoint{ asio::ip::tcp::v4(), evaluatePortNumber(argc, argv) }, ioContext{ ioContext }
	{}

private:
	asio::ip::port_type evaluatePortNumber(const int argc, char* argv[]) const;

public:
	asio::ip::tcp::endpoint endpoint;
	asio::io_context& ioContext;
};

class Controller : public ClientSessionOwner
{
public:
	using Acceptor = asio::ip::tcp::acceptor;

	Controller(const ControllerInitParams init);
	Controller(const Controller&) = delete;
	Controller& operator=(const Controller&) = delete;
	Controller(Controller&&) = delete;
	Controller& operator=(Controller&&) = delete;

	static Controller& start(const ControllerInitParams init)
	{
		instance = std::make_unique<Controller>(init);

		return *instance;
	}

	static Controller& get()
	{
		return *instance;
	}

	asio::awaitable<void> start();

	std::shared_ptr<SCS::SimResponseSink> getClientSession(const ClientIdType clientId) final;

private:
	static inline std::unique_ptr<Controller> instance = nullptr;

	std::vector<std::shared_ptr<ClientSession>> activeClientSessions;
	Acceptor acceptor;
};

};

#endif // SCS_CONTROLLER
