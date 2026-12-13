#ifndef SCS_GAME_DATA_BUCKET
#define SCS_GAME_DATA_BUCKET

#include <optional>
#include <vector>

namespace SCS
{

template <class Data, template<class> class Container = std::vector>
class GameDataBucket
{
	GameDataBucket() = default;
public:
	using GameData = Data;
	using Bucket = Container<GameData>;

	GameDataBucket(const GameDataBucket&) = delete;
	GameDataBucket(GameDataBucket&&) = delete;
	GameDataBucket& operator=(const GameDataBucket&) = delete;
	GameDataBucket& operator=(GameDataBucket&&) = delete;

	static GameDataBucket& get()
	{
		static GameDataBucket instance;

		return instance;
	}

	template <class Id>
	std::optional<GameData> find(const Id dataId);

	const Bucket& getBucket() const noexcept { return bucket; }
	void storeBucket(Bucket&& toStore) noexcept { bucket = std::move(toStore); }

private:
	Bucket bucket;
};

};

#endif // !SCS_GAME_DATA_BUCKET
