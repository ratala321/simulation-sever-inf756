#ifndef SCS_SIMULATION_SESSION
#define SCS_SIMULATION_SESSION

#include "client_id.h"
#include "start_simulation_config.h"
#include "simulation_map.h"
#include "ruleset.h"
#include "sim_response_sink.h"
#include "sim_ai_request.h"
#include "sim_ai_response.h"
#include "simulation_clock.h"

#include "mouse.h"
#include "world_object.h"

#include <memory>
#include <vector>

namespace SCS
{

struct invalid_config_map {};
struct invalid_config_ruleset {};
struct cant_find_sim_response_sink {};

class SimulationSession
{
public:
	SimulationSession(const ClientIdType clientId, const StartSimulationConfig config);

	SimulationAiRequest getAiRequest() const;
	void update(const std::vector<SCS::Decision>& decisions);
	void sendSimStateToSink();

public:
	SCS::SimulationClock clock{ 60'000, 1'000 };

private:
	Simulation::SimulationMap map;
	Simulation::Ruleset ruleset;
	std::vector<Mouse> mice;
	std::vector<WorldObject> objects;
	std::weak_ptr<SCS::SimResponseSink> simResponseSink;
};

};

#endif // !SCS_SIMULATION_SESSION
