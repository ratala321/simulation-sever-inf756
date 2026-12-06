#ifndef SCS_RPC_SERIALIZE_JSON
#define SCS_RPC_SERIALIZE_JSON

#include "rpc_message_buffer.h"
#include "rpc_message_header.h"
#include "response_body.h"

#include "start_simulation_config.h"

#include "serialization.h"
#include "simulation_datatype_serialization_json.h"

#include <nlohmann/json.hpp>

#include <string>

namespace SCS
{
	// TODO SCS-47: move into its own folder, and include the definitions here.
	NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(StartSimulationConfig, mapId, rulesetId)
};

namespace SCS::RPC
{
	NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(StartSimulationResponseBody, simulationId, isStarted)
	NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SimulationResponse, mapId, mice, objects)

	template <class T>
	T deserializeRpcJsonBody(const ReadRawBuffer buffer, const size_t bufferSize)
	{
		auto parsed = nlohmann::json::parse(buffer, buffer + bufferSize);
		return parsed.get<T>();
	}

	template <class T>
	WriteBuffer serializeRpcJsonBody(const T& toSerialize, const RpcMessageType msgType)
	{
		using RawEnumType = std::underlying_type_t<RpcMessageType>;

		static constexpr size_t sizeOfHeader = sizeof(msgType);

		const nlohmann::json j = toSerialize;
		const std::string dump = j.dump();


		const SCS::RPC::JsonSizeType jsonSize = static_cast<SCS::RPC::JsonSizeType>(dump.size());

		WriteBuffer result;
		result.resize(sizeOfHeader + sizeof(jsonSize) + dump.size());

		auto temp = SCS::Serialization::serializeRaw(result.data(), static_cast<RawEnumType>(msgType));
		temp = SCS::Serialization::serializeRaw(temp, jsonSize);
		std::memcpy(temp, dump.data(), dump.size());

		return result;
	}
};

#endif // !SCS_RPC_SERIALIZE_JSON