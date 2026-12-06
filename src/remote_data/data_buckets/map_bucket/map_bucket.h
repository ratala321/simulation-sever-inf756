#ifndef SCS_MAP_BUCKET
#define SCS_MAP_BUCKET

#include "simulation_definitions.h"
#include "simulation_map.h"

#include <optional>
#include <vector>

namespace SCS
{

class MapBucket
{
	MapBucket() = default;
public:
	using Maps = std::vector<Simulation::SimulationMap>;

	MapBucket(const MapBucket&) = delete;
	MapBucket(MapBucket&&) = delete;
	MapBucket& operator=(const MapBucket&) = delete;
	MapBucket& operator=(MapBucket&&) = delete;

	static MapBucket& get()
	{
		static MapBucket bucket;

		return bucket;
	}

	const std::optional<Simulation::SimulationMap> findMap(const MapId mapId) const noexcept;

	const Maps& getMaps() const noexcept { return maps; }
	void storeMaps(Maps&& toStore) noexcept { maps = std::move(toStore); }

private:
	Maps maps;
};

};

#endif // !SCS_MAP_BUCKET
