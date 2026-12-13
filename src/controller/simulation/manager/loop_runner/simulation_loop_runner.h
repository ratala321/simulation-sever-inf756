#ifndef SCS_SIMULATION_LOOP_RUNNER
#define SCS_SIMULATION_LOOP_RUNNER

#include "simulation_session.h"
#include "sim_ai_client.h"

#include <mutex>
#include <optional>
#include <vector>

namespace SCS
{

struct SimulationLoopRunner
{
	void operator()();

	std::vector<SimulationSession*> sortSimulationsOnRunState();
	nlohmann::json sendAiRequest(std::vector<SCS::SimulationSession*>& simsToRun, std::optional<SCS::SimulationAiClient>& aiClient);

	std::vector<SimulationSession>& simulations;
	std::mutex& mutateSimulationsLock;
};

};

#endif // !SCS_SIMULATION_LOOP_RUNNER
