#ifndef SCS_CLIENT_SESSION
#define SCS_CLIENT_SESSION

#include "client_id.h"
#include "event_signal.h"
#include "message_channel.h"
#include "network_definitions.h"
#include "socket_owner.h"
#include "sim_response_sink.h"

#include <atomic>
#include <cstdint>
#include <memory>

namespace SCS
{

class ClientSession : public std::enable_shared_from_this<ClientSession>, public SCS::SocketOwner, public SCS::SimResponseSink
{
public:
	explicit ClientSession(SocketTCP socket) noexcept;
	ClientSession(const ClientSession&) = delete;
	ClientSession& operator=(const ClientSession&) = delete;
	ClientSession(ClientSession&& other) noexcept = default;
	ClientSession& operator=(ClientSession&& other) noexcept = default;

	void start();
	void listen();

	void sendSimResponse(const RPC::SimulationResponse toSend) final;

	ClientIdType getClientId() const noexcept { return clientId; }

	SCS::Lang::EventSignal<SCS::ClientIdType> onConnexionLost;

private:
	constinit static inline std::atomic<SCS::ClientIdType> clientIdCounter{ 0 };

	SocketTCP socket;
	SCS::ClientIdType clientId;
	MessageChannel channel;
};

};

#endif // !SCS_CLIENT_SESSION
