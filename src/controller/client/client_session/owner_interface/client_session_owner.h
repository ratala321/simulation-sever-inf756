#ifndef SCS_CLIENT_SESSION_OWNER
#define SCS_CLIENT_SESSION_OWNER

#include "client_id.h"
#include "sim_response_sink.h"

#include <memory>

namespace SCS
{

struct ClientSessionOwner
{
	virtual ~ClientSessionOwner() = default;

	std::shared_ptr<SCS::SimResponseSink> virtual getClientSession(const ClientIdType clientId) = 0;

	static ClientSessionOwner* get()
	{
		return instance;
	}

protected:
	ClientSessionOwner(ClientSessionOwner* owner)
	{
		instance = owner;
	}

	static inline ClientSessionOwner* instance;
};

};

#endif // !SCS_CLIENT_SESSION_OWNER
