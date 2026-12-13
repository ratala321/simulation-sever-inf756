#include "simulation_session.h"
#include "client_session_owner.h"
#include "map_bucket.h"
#include "ruleset_bucket.h"

#include "initial_placement_algo.h"
#include "mouse_interact_system.h"
#include "mouse_move_system.h"

namespace SCS
{

Simulation::SimulationMap findMap(MapId mapId)
{
	auto optMap = SimMapBucket::get().SimMapBucket::find(mapId);

	if (not optMap)
	{
		throw invalid_config_map{};
	}

	return *optMap;
}

Simulation::Ruleset findRuleset(RulesetId rulesetId)
{
	auto optRuleset = SCS::RulesetBucket::get().find(rulesetId);

	if (not optRuleset || optRuleset->objectRules.size() != static_cast<size_t>(WorldObjectType::Count))
	{
		throw invalid_config_ruleset{};
	}

	return *optRuleset;
}

std::weak_ptr<SCS::SimResponseSink> findClientSession(const ClientIdType clientId)
{
	if (auto* csOwner = SCS::ClientSessionOwner::get())
	{
		return csOwner->getClientSession(clientId);
	}

	throw cant_find_sim_response_sink{};
}

SimulationSession::SimulationSession(const ClientIdType clientId, const StartSimulationConfig config)
	: map{ findMap(config.mapId) }, ruleset{ findRuleset(config.rulesetId) },
	clock{ ruleset.maxSimulationTime, ruleset.servorTick },
	simResponseSink{ findClientSession(clientId) }
{
	mice.resize(2);
	objects.resize(2);
	SCS::placeMiceAndCheese(map, mice, objects);
}


SimulationAiRequest SimulationSession::getAiRequest() const
{
	return SimulationAiRequest{ .mapId = map.id, .mice = mice, .objects = objects};
}

void SimulationSession::update(const std::vector<SCS::Decision>& decisions)
{
	for (const auto& d : decisions)
	{
		auto mouseIterator = std::find_if(std::begin(mice), std::end(mice), [mouseId = d.mouseId](const auto& mouse) { return mouse.id == mouseId; });
		if (mouseIterator != std::end(mice))
		{
			MouseMoveSystem::operator()(map, *mouseIterator, d);

			if (const std::optional<ContextualState>& context = mouseIterator->contextualState; context.has_value())
			{
				if (context->foundExit)
				{
					mice.erase(mouseIterator);
					continue;
				}
			}

			MouseInteractSystem::operator()(*mouseIterator, d, objects, ruleset.objectRules);
		}
	}
}

void SimulationSession::sendSimStateToSink()
{
	if (auto sink = simResponseSink.lock())
	{
		// TODO SCS-54: avoid copy of mice and objects
		sink->sendSimResponse({ .mapId = map.id, .mice = mice, .objects = objects });
	}
}

};
