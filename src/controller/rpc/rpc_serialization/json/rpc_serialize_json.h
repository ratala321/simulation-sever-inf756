#ifndef SCS_RPC_SERIALIZE_JSON
#define SCS_RPC_SERIALIZE_JSON

#include "rpc_message_buffer.h"

#include "start_simulation_config.h"

#include <nlohmann/json.hpp>

#include <string>

namespace SCS
{
	NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(StartSimulationConfig, mapId, rulesetId)
};

namespace SCS::RPC
{
	template <class T>
	T deserializeRpcJsonBody(const ReadRawBuffer buffer, const size_t bufferSize)
	{
		auto parsed = nlohmann::json::parse(buffer, buffer + bufferSize);
		return parsed.get<T>();
	}
};

#endif // !SCS_RPC_SERIALIZE_JSON