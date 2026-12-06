#include "simulation_session.h"
#include "client_session_owner.h"
#include "map_bucket.h"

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
}

void SimulationSession::update()
{
	// TODO SCS-13: loop the simulation here!
	// TODO : track time, and interval. currentInterval += deltaTime; if (currentInterval >= targetStepInterval)
	// TODO : save the response into a container managed by the simulation_manager.
	//			The simulation manager is responsible for sending the simulation response back to the client.
	/*
	ALGO
	currentInterval += deltaTime;
	if currentInterval < targetInterval return

	if totalTime >= maxAllowedTime
		-> mark this simulation session to be closed to the manager

	parse the current state into json   |
	mockup call to aiServer				|----> that part could be a function before udpate; so we would start update knowing what decisions have been made.
	parse the ai response				|
	call each gameplay system (fight, move, eat) in order.
	save the updated state to json || mark myself as sendable to client
		-> send to manager
	*/
	return;
	if (auto sink = simResponseSink.lock())
	{
		std::vector<Mouse> mice;
		Mouse m{ .id = 109, .state = { .hunger = 100, .sanity = 50, .alive = true }, .position = { 0, 0 },.contextualState = {}, .aiAlgorithm = AiAlgorithm::random };
		mice.push_back(std::move(m));
		WorldObject w{ .id = 987, .type = WorldObjectType::Cheese, .position = { 1, 1 } };
		std::vector<WorldObject> objects;
		objects.push_back(std::move(w));
		sink->sendSimResponse({.mapId = 0, .mice = std::move(mice), .objects = std::move(objects)});
	}
}

};
