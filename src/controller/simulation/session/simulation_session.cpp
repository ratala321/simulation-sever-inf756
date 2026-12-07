#include "simulation_session.h"
#include "client_session_owner.h"
#include "map_bucket.h"
#include "initial_placement_algo.h"

namespace SCS
{

Simulation::SimulationMap findMap(MapId mapId)
{
	auto optMap = MapBucket::get().findMap(mapId);
	if (not optMap)
	{
		throw invalid_config_map{};
	}

	return *optMap;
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
	: map{ findMap(config.mapId) }, rulesetId{ config.rulesetId }, simResponseSink{ findClientSession(clientId) }
{
	mice.resize(5);
	objects.resize(5);
	SCS::placeMiceAndCheese(map, mice, objects);
}


SimulationAiRequest SimulationSession::getAiRequest() const
{
	return SimulationAiRequest{ .mapId = map.id, .mice = mice, .objects = objects};
}

void SimulationSession::update(const std::vector<SCS::Decision>& decisions)
{
	/*
	call each gameplay system (fight, move, eat) in order.
	*/

	return;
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
