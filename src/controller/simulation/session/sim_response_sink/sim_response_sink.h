#ifndef SCS_SIM_RESPONSE_SINK
#define SCS_SIM_RESPONSE_SINK

#include "response_body.h"

namespace SCS
{

struct SimResponseSink
{
	virtual ~SimResponseSink() = default;
	virtual void sendSimResponse(const RPC::SimulationResponse toSend) = 0;
};

};

#endif // !SCS_SIM_RESPONSE_SINK