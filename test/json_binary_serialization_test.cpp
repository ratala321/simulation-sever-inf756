#include "rpc_serialize_json.h"

#include <gtest/gtest.h>

#include <cstdint>
#include <cstring>
#include <string_view>
#include <vector>

using namespace SCS::RPC;
using namespace SCS;

namespace
{

std::vector<uint8_t> toBytes(std::string_view text)
{
	std::vector<uint8_t> bytes(text.size());
	if (!text.empty())
	{
		std::memcpy(bytes.data(), text.data(), text.size());
	}
	return bytes;
}

};

TEST(RpcSerializeJsonTest, DeserializesValidStartSimulationConfig)
{
	auto raw = toBytes(R"({"mapId": 42, "rulesetId": 7})");

	const auto config = deserializeRpcJsonBody<StartSimulationConfig>(raw.data(), raw.size());

	EXPECT_EQ(config.mapId, 42);
	EXPECT_EQ(config.rulesetId, 7);
}

TEST(RpcSerializeJsonTest, IgnoresExtraFieldsInJsonObject)
{
	auto raw = toBytes(R"({"mapId": 10, "rulesetId": 3, "extraField": "ignored"})");

	const auto config = deserializeRpcJsonBody<StartSimulationConfig>(raw.data(), raw.size());

	EXPECT_EQ(config.mapId, 10);
	EXPECT_EQ(config.rulesetId, 3);
}

TEST(RpcSerializeJsonTest, MissingFieldThrowsOutOfRange)
{
	auto raw = toBytes(R"({"mapId": 10})");

	EXPECT_THROW(
		(void)deserializeRpcJsonBody<StartSimulationConfig>(raw.data(), raw.size()),
		nlohmann::json::out_of_range);
}

TEST(RpcSerializeJsonTest, WrongFieldTypeThrowsTypeError)
{
	auto raw = toBytes(R"({"mapId": "not_an_int", "rulesetId": 3})");

	EXPECT_THROW(
		(void)deserializeRpcJsonBody<StartSimulationConfig>(raw.data(), raw.size()),
		nlohmann::json::type_error);
}

TEST(RpcSerializeJsonTest, MalformedJsonThrowsParseError)
{
	auto raw = toBytes(R"({"mapId": 10, "rulesetId":)");

	EXPECT_THROW(
		(void)deserializeRpcJsonBody<StartSimulationConfig>(raw.data(), raw.size()),
		nlohmann::json::parse_error);
}

TEST(RpcSerializeJsonTest, EmptyBufferThrowsParseError)
{
	EXPECT_THROW(
		(void)deserializeRpcJsonBody<StartSimulationConfig>(nullptr, 0),
		nlohmann::json::parse_error);
}