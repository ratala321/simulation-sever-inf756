#ifndef SCS_SIMULATION_SESSION
#define SCS_SIMULATION_SESSION

#include "start_simulation_config.h"
#include "simulation_map.h"

namespace SCS
{

struct invalid_config_map {};

class SimulationSession
{
public:
	SimulationSession(const StartSimulationConfig config);

	void update();

private:
	Simulation::SimulationMap map;
	RulesetId rulesetId;
};

};

#endif // !SCS_SIMULATION_SESSION
