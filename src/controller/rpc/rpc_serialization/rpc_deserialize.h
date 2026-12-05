#ifndef SCS_RPC_DESERIALIZE
#define SCS_RPC_DESERIALIZE

#include "rpc_message_body.h"
#include "rpc_message_buffer.h"
#include "rpc_message_header.h"
#include "rpc_message_type.h"

#include <variant>

namespace SCS::RPC
{

struct non_supported_message_type_for_deserialization {};
struct json_body_buffer_size {};

using BodyBufferSize = std::variant<size_t, json_body_buffer_size>;

RpcMessageHeader deserializeHeader(const ReadRawBuffer headerBuffer) noexcept;
JsonSizeType deserializeJsonBodySize(const ReadRawBuffer jsonBodySizeBuffer) noexcept;
DeserializationResult deserializeBody(const RpcMessageHeader header, const ReadRawBuffer bodyBuffer, const size_t bodySize);

BodyBufferSize getBodyBufferSize(const RpcMessageType type);

template<RpcMessageType T>
DeserializationResult deserialize(const ReadRawBuffer toDeserialize, const size_t bufferSize);

template<>
DeserializationResult deserialize<RpcMessageType::idSync>(const ReadRawBuffer toDeserialize, const size_t bufferSize);

template<>
DeserializationResult deserialize<RpcMessageType::ping>(const ReadRawBuffer toDeserialize, const size_t bufferSize);

template<>
DeserializationResult deserialize<RpcMessageType::startSimulation>(const ReadRawBuffer toDeserialize, const size_t bufferSize);

};

#endif // !SCS_RPC_DESERIALIZE
