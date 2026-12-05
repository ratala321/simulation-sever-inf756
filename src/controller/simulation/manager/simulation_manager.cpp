#include "simulation_manager.h"

#include "simulation_loop_runner.h"

#include <thread>

namespace SCS
{

SimulationManager::SimulationManager()
	: simulationLoopThread{ SimulationLoopRunner{ runningSimulations, mutateSimulationsLock } }
{
}

SimulationId SimulationManager::addSimulation(const SCS::StartSimulationConfig config)
{
	std::scoped_lock _{ mutateSimulationsLock };

	runningSimulations.emplace_back(config);

	return nextSimulationId++;
}

};