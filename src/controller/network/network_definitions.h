#ifndef SCS_NETWORK_DATATYPES
#define SCS_NETWORK_DATATYPES

#include <asio/ip/tcp.hpp>

namespace SCS
{
	using SocketTCP = asio::ip::tcp::socket;
	using ResolverTCP = asio::ip::tcp::resolver;
	using ClientEndpointTCP = ResolverTCP::results_type;

}

#endif // !SCS_NETWORK_DATATYPES
