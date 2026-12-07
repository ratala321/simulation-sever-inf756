#ifndef SCS_SIMULATION_DATATYPE_SERIALIZE
#define SCS_SIMULATION_DATATYPE_SERIALIZE

#include "mouse.h"
#include "position2d.h"
#include "world_object.h"

#include <optional>
#include <nlohmann/json.hpp>

namespace SCS
{

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MouseState, hunger, sanity, alive)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Position, x, y)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(WorldObject, id, type, position)

inline void to_json(nlohmann::json& j, Orientation orientation)
{
	j = static_cast<int32_t>(orientation);
}
inline void from_json(const nlohmann::json& j, Orientation& orientation)
{
	orientation = static_cast<Orientation>(j.get<int32_t>());
}

inline void to_json(nlohmann::json& j, AiAlgorithm algo)
{
	j = static_cast<int32_t>(algo);
}
inline void from_json(const nlohmann::json& j, AiAlgorithm& algo)
{
	algo = static_cast<AiAlgorithm>(j.get<int32_t>());
}

inline void to_json(nlohmann::json& j, const ContextualState& ctx)
{
	j = nlohmann::json::object();

	if (ctx.fight.has_value())
	{
		j["fight"] = *ctx.fight;
	}
}
inline void from_json(const nlohmann::json& j, ContextualState& ctx)
{
	if (j.contains("fight") && !j["fight"].is_null())
	{
		ctx.fight = j["fight"].get<bool>();
	}
	else
	{
		ctx.fight = std::nullopt;
	}
}

inline void to_json(nlohmann::json& j, const Mouse& m)
{
	j = nlohmann::json{
		{ "id", m.id },
		{ "state", m.state },
		{ "position", m.position },
		{ "orientation", m.orientation },
		{ "aiAlgorithm", m.aiAlgorithm },
	};

	if (m.contextualState.has_value())
	{
		j["contextualState"] = *m.contextualState;
	}
}
inline void from_json(const nlohmann::json& j, Mouse& m)
{

	j.at("id").get_to(m.id);
	j.at("state").get_to(m.state);
	j.at("position").get_to(m.position);
	j.at("orientation").get_to(m.orientation);
	j.at("aiAlgorithm").get_to(m.aiAlgorithm);

	if (j.contains("contextualState") && !j["contextualState"].is_null())
	{
		m.contextualState = j["contextualState"].get<ContextualState>();
	}
	else
	{
		m.contextualState = std::nullopt;
	}
}

inline void to_json(nlohmann::json& j, WorldObjectType type)
{
	j = static_cast<int32_t>(type);
}
inline void from_json(const nlohmann::json& j, WorldObjectType& type)
{
	type = static_cast<WorldObjectType>(j.get<int32_t>());
}

};

#endif // !SCS_SIMULATION_DATATYPE_SERIALIZE