#ifndef SCS_GAME_DATA_CLIENT
#define SCS_GAME_DATA_CLIENT

#include <httplib.h>

#include <memory>
#include <optional>
#include <string_view>
#include <vector>

namespace SCS
{

struct failed_to_start_client {};
struct client_is_not_started {};

class GameDataClient
{
public:
	GameDataClient(const std::string_view host, const int port);
	~GameDataClient() = default;
	GameDataClient(const GameDataClient&) = delete;
	GameDataClient(GameDataClient&&) = default;
	GameDataClient& operator=(const GameDataClient&) = delete;
	GameDataClient& operator=(GameDataClient&&) = default;

	void start(const std::string_view host, const int port);
	void close();

	bool isStarted() const noexcept;

	template <class Data>
	std::optional<Data> getData();

private:
	httplib::Client client;
};

};

#endif // !SCS_GAME_DATA_CLIENT