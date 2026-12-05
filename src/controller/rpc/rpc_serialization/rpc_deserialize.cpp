#include "rpc_deserialize.h"

#include "serialization.h"
#include "json/rpc_serialize_json.h"

#include <type_traits>

namespace SCS::RPC
{

RpcMessageHeader deserializeHeader(const ReadRawBuffer headerBuffer) noexcept
{
	std::underlying_type_t<SCS::RPC::RpcMessageType> nonEnumType;
	SCS::Serialization::deserializeRaw(headerBuffer, nonEnumType);

	return  { .type = static_cast<SCS::RPC::RpcMessageType>(nonEnumType) };
}

JsonSizeType deserializeJsonBodySize(const ReadRawBuffer jsonBodySizeBuffer) noexcept
{
	SCS::RPC::JsonSizeType jsonSize;
	SCS::Serialization::deserializeRaw(jsonBodySizeBuffer, jsonSize);

	return jsonSize;
}

BodyBufferSize getBodyBufferSize(const RpcMessageType type)
{
	switch (type)
	{
	case RpcMessageType::idSync:
		return std::is_empty_v<MessageRequestBody<RpcMessageType::idSync>> ? 0 : sizeof(MessageRequestBody<RpcMessageType::idSync>);
	case RpcMessageType::ping:
		return std::is_empty_v<MessageRequestBody<RpcMessageType::ping>> ? 0 : sizeof(MessageRequestBody<RpcMessageType::ping>);
	case RpcMessageType::startSimulation:
		return json_body_buffer_size{};
	}

	throw non_supported_message_type_for_deserialization{};
}

DeserializationResult deserializeBody(const RpcMessageHeader header, const ReadRawBuffer bodyBuffer, const size_t bodySize)
{
	switch (header.type)
	{
	case RpcMessageType::idSync:
		return deserialize<RpcMessageType::idSync>(bodyBuffer, bodySize);
	case RpcMessageType::ping:
		return deserialize<RpcMessageType::ping>(bodyBuffer, bodySize);
	case RpcMessageType::startSimulation:
		return deserialize<RpcMessageType::startSimulation>(bodyBuffer, bodySize);
	}

	throw non_supported_message_type_for_deserialization{};
}

template<>
DeserializationResult deserialize<RpcMessageType::idSync>(const ReadRawBuffer toDeserialize, const size_t bufferSize)
{
	SCS::ClientIdType clientId;
	SCS::Serialization::deserializeRaw(toDeserialize, clientId);

	return IdSyncMessageBody{ .assignedId = clientId };
}

template<>
DeserializationResult deserialize<RpcMessageType::ping>(const ReadRawBuffer toDeserialize, const size_t bufferSize)
{
	return PingMessageBody{};
}

template<>
DeserializationResult deserialize<RpcMessageType::startSimulation>(const ReadRawBuffer toDeserialize, const size_t bufferSize)
{
	const SCS::StartSimulationConfig ssc =
		SCS::RPC::deserializeRpcJsonBody<SCS::StartSimulationConfig>(toDeserialize, bufferSize);

	return StartSimulationRequestBody{ ssc };
}

};
