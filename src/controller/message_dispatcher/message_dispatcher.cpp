#include "message_dispatcher.h"

#include "visitor.h"

#include "all_message_processor.h"

#include <variant>

namespace SCS::MessageDispatcher
{

asio::awaitable<void> registerMessage(MessageData toRegister)
{
	co_await std::visit(
		SCS::Lang::Visitor
		{
			[](const std::monostate) -> asio::awaitable<void>
			{
				co_return;
			},
			[&toRegister](const auto& msg) -> asio::awaitable<void>
			{
				co_await SCS::RPC::Processor::processRpcMessage(toRegister.client, toRegister.clientId, toRegister.socket, msg);
			},
		},
		toRegister.message
	);
}

};