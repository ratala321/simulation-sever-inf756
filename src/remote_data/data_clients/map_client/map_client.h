#ifndef SCS_MAP_CLIENT
#define SCS_MAP_CLIENT

#include "map_bucket.h"

#include <memory>
#include <optional>
#include <string_view>
#include <vector>

namespace SCS
{

struct failed_to_start_client {};
struct client_is_not_started {};

class MapClient
{
public:
	MapClient();
	MapClient(const std::string_view host, const int port);
	~MapClient();
	MapClient(const MapClient&) = delete;
	MapClient(MapClient&&);
	MapClient& operator=(const MapClient&) = delete;
	MapClient& operator=(MapClient&&);

	void start(const std::string_view host, const int port);
	void close();

	bool isStarted() const noexcept;

	std::optional<MapBucket::Maps> getAllMaps();

private:
	struct Impl;
	std::unique_ptr<Impl> pimpl;
};

};

#endif // !SCS_MAP_CLIENT