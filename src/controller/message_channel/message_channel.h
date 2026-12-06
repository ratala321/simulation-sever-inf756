#ifndef SCS_MESSAGE_CHANNEL
#define SCS_MESSAGE_CHANNEL

#include "rpc_message_body.h"

#include <asio/experimental/channel.hpp>

namespace SCS
{
	using ChannelContent = std::variant<SCS::RPC::DeserializationResult, SCS::RPC::SimulationResponse>;
	using MessageChannel = asio::experimental::channel<void(asio::error_code, ChannelContent)>;
};

#endif // !SCS_MESSAGE_CHANNEL
