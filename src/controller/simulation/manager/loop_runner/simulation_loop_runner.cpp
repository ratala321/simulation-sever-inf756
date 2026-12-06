#include "simulation_loop_runner.h"
#include "sim_ai_client.h"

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

		std::vector<Mouse> mice;
		Mouse m{ .id = 109, .state = { .hunger = 100, .sanity = 50, .alive = true }, .position = { 0, 0 },.contextualState = {}, .aiAlgorithm = AiAlgorithm::random };
		mice.push_back(std::move(m));
		WorldObject w{ .id = 987, .type = WorldObjectType::Cheese, .position = { 1, 1 } };
		std::vector<WorldObject> objects;
		objects.push_back(std::move(w));
		aiClient->sendAiRequest({
			SCS::SimulationAiRequest{ .mapId = 111, .mice = mice, .objects = objects },
			SCS::SimulationAiRequest{ .mapId = 222, .mice = mice, .objects = objects },
			SCS::SimulationAiRequest{ .mapId = 333, .mice = mice, .objects = objects }
		});

		auto j = aiClient->waiter.Wait();

		// need to wait for ai response

		for (auto& s : simulations)
		{
			s.update();
		}
	}
}

};