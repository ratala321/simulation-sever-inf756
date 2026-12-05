#ifndef SCS_MAP_CLIENT
#define SCS_MAP_CLIENT

#include "map_bucket.h"

#include <memory>
#include <optional>
#include <vector>

namespace SCS
{

struct failed_to_start_client {};
struct client_is_not_started {};

class MapClient
{
	MapClient();
public:
	~MapClient();
	MapClient(const MapClient&) = delete;
	MapClient(MapClient&&) = delete;
	MapClient& operator=(const MapClient&) = delete;
	MapClient& operator=(MapClient&&) = delete;

	static MapClient& get()
	{
		static MapClient client;

		return client;
	}

	void start();
	void close();

	bool isStarted() const noexcept;

	std::optional<MapBucket::Maps> getAllMaps();

private:
	struct Impl;
	std::unique_ptr<Impl> pimpl;
};

};

#endif // !SCS_MAP_CLIENT