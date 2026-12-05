#ifndef SCS_RPC_MESSAGE_HEADER
#define SCS_RPC_MESSAGE_HEADER

#include "rpc_message_type.h"
#include "rpc_message_buffer.h"

#include <array>
#include <cstdint>

namespace SCS::RPC
{

using JsonSizeType = uint32_t;

using HeaderBuffer = std::array<BufferBaseType, sizeof(RpcMessageType) / sizeof(BufferBaseType)>;
using JsonSizeBuffer = std::array<BufferBaseType, sizeof(JsonSizeType) / sizeof(BufferBaseType)>;

struct RpcMessageHeader
{
	RpcMessageType type;
};

};

#endif // !SCS_RPC_MESSAGE_HEADER
