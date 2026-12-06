#ifndef SCS_SIMULATION_SESSION
#define SCS_SIMULATION_SESSION

#include "client_id.h"
#include "start_simulation_config.h"
#include "simulation_map.h"
#include "sim_response_sink.h"

#include <memory>

namespace SCS
{

struct invalid_config_map {};
struct cant_find_sim_response_sink {};

class SimulationSession
{
public:
	SimulationSession(const ClientIdType clientId, const StartSimulationConfig config);

	void update();

private:
	Simulation::SimulationMap map;
	RulesetId rulesetId;
	std::weak_ptr<SCS::SimResponseSink> simResponseSink;
};

};

#endif // !SCS_SIMULATION_SESSION
