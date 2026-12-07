#include "simulation_loop_runner.h"
#include "sim_ai_response.h"

namespace SCS
{

void SimulationLoopRunner::operator()()
{
	while (true)
	{
		std::unique_lock ul(mutateSimulationsLock, std::try_to_lock);
		if (not ul.owns_lock()) { continue; }

		auto& aiClient = SCS::SimulationAiClientInstance::get().client;

		if (not aiClient) { continue; }

		auto simsToRun = getSimsToRun();
		// TODO SCS-28: getSimToDestroy

		nlohmann::json aiResponseJson = sendAiRequest(simsToRun, aiClient);
		std::vector<SCS::SimulationAiResponse> simAiResponse = aiResponseJson;

		for (size_t i = 0; i < simAiResponse.size() && i < simsToRun.size(); ++i)
		{
			simsToRun[i]->update(simAiResponse[i].decisions);
		}

		for (auto& s : simsToRun)
		{
			s->sendSimStateToSink();
		}
	}
}

std::vector<SimulationSession*> SimulationLoopRunner::getSimsToRun()
{
	std::vector<SimulationSession*> simToRun;
	simToRun.reserve(simulations.size());

	for (auto& s : simulations)
	{
		s.clock.updateTimeStamp();
		if (s.clock.shouldRunSim())
		{
			simToRun.push_back(&s);
		}
	}

	return simToRun;
}

nlohmann::json SimulationLoopRunner::sendAiRequest(std::vector<SCS::SimulationSession*>& simsToRun, std::optional<SCS::SimulationAiClient>& aiClient)
{
	std::vector<SimulationAiRequest> toSend;
	toSend.reserve(simsToRun.size());

	for (auto s : simsToRun)
	{
		toSend.push_back(s->getAiRequest());
	}

	aiClient->sendAiRequest(toSend);

	return aiClient->waiter.Wait();
}

};