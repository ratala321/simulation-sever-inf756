#include "simulation_loop_runner.h"
#include "sim_ai_response.h"

#include <spdlog/spdlog.h>

namespace SCS
{

void SimulationLoopRunner::operator()()
{
	while (true)
	{
		std::this_thread::sleep_for(std::chrono::milliseconds(16));

		std::unique_lock ul(mutateSimulationsLock, std::try_to_lock);
		if (not ul.owns_lock()) { continue; }

		auto& aiClient = SCS::SimulationAiClientInstance::get().client;

		if (not aiClient) { continue; }

		auto simsToRun = getSimsToRun();
		if (simsToRun.size() == 0) { continue; }
		// TODO SCS-28: getSimToDestroy

		nlohmann::json aiResponseJson = sendAiRequest(simsToRun, aiClient);
		std::vector<std::vector<SCS::Decision>> simAiResponse;
		try
		{
			 simAiResponse = aiResponseJson;
		}
		catch (...)
		{
			spdlog::warn("Failed to parse aiResponseJson.");
			continue;
		}

		for (size_t i = 0; i < simAiResponse.size() && i < simsToRun.size(); ++i)
		{
			simsToRun[i]->update(simAiResponse[i]);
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