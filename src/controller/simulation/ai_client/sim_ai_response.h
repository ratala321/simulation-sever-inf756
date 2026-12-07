#ifndef SCS_SIMULATION_AI_RESPONSE
#define SCS_SIMULATION_AI_RESPONSE

#include "simulation_datatype_serialization_json.h"

#include <nlohmann/json.hpp>

#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

namespace SCS
{
    enum class ActionType : int
    {
        Move = 0,
        EatCheese = 1,
        Fight = 2
    };

    struct InteractAction
    {
        ActionType actionType = ActionType::EatCheese;
        int objectId = 0;
    };

    struct MoveAction
    {
        ActionType actionType = ActionType::Move;
        Position position{};
    };

    using Action = std::variant<MoveAction, InteractAction>;

    struct Decision
    {
        int mouseId = 0;
        std::vector<Action> actions;
    };

    struct SimulationAiResponse
    {
        std::vector<Decision> decisions;
    };

    // --- nlohmann::json conversions ---

    inline void to_json(nlohmann::json& j, const Action& act)
    {
        std::visit([&j](const auto& concrete) {
            using T = std::decay_t<decltype(concrete)>;
            if constexpr (std::is_same_v<T, MoveAction>)
            {
                j = nlohmann::json{
                    { "ignore", "moveAction" },
                    { "actionType", concrete.actionType },
                    { "position", concrete.position }
                };
            }
            else if constexpr (std::is_same_v<T, InteractAction>)
            {
                j = nlohmann::json{
                    { "ignore", "interactAction" },
                    { "actionType", concrete.actionType },
                    { "objectId", concrete.objectId }
                };
            }
            }, act);
    }

    inline void from_json(const nlohmann::json& j, Action& act)
    {
        std::string discriminator = j.at("ignore").get<std::string>();
        if (discriminator == "moveAction")
        {
            MoveAction m;
            m.actionType = j.at("actionType").get<ActionType>();
            j.at("position").get_to(m.position);
            act = std::move(m);
        }
        else if (discriminator == "interactAction")
        {
            InteractAction ia;
            ia.actionType = j.at("actionType").get<ActionType>();
            ia.objectId = j.at("objectId").get<int>();
            act = std::move(ia);
        }
        else
        {
            throw std::runtime_error("Unknown action discriminator: " + discriminator);
        }
    }

    inline void to_json(nlohmann::json& j, const Decision& d)
    {
        j = nlohmann::json{
            { "mouseId", d.mouseId },
            { "actions", d.actions }
        };
    }

    inline void from_json(const nlohmann::json& j, Decision& d)
    {
        j.at("mouseId").get_to(d.mouseId);
        j.at("actions").get_to(d.actions);
    }

    inline void to_json(nlohmann::json& j, const SimulationAiResponse& payload)
    {
        j = nlohmann::json{
            { "decisions", payload.decisions }
        };
    }

    inline void from_json(const nlohmann::json& j, SimulationAiResponse& payload)
    {
        j.at("decisions").get_to(payload.decisions);
    }
};

#endif // !SCS_SIMULATION_AI_RESPONSE