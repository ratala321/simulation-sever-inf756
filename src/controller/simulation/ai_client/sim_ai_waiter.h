#ifndef SCS_SIMULATION_AI_RESPONSE_WAITER
#define SCS_SIMULATION_AI_RESPONSE_WAITER

#include <condition_variable>
#include <mutex>
#include <optional>
#include <nlohmann/json.hpp>

namespace SCS
{

class AiResponseWaiter
{
public:
    AiResponseWaiter() = default;
    AiResponseWaiter(const AiResponseWaiter&) = delete;
    AiResponseWaiter& operator=(const AiResponseWaiter&) = delete;

    AiResponseWaiter(AiResponseWaiter&& other) noexcept
    {
        std::lock_guard<std::mutex> lock(other.mutex);
        ready = other.ready;
        response = std::move(other.response);
        other.ready = false;
        other.response.reset();
    }

    AiResponseWaiter& operator=(AiResponseWaiter&& other) noexcept
    {
        if (this != &other)
        {
            std::scoped_lock lock(mutex, other.mutex);
            ready = other.ready;
            response = std::move(other.response);
            other.ready = false;
            other.response.reset();
        }
        return *this;
    }

	void Notify(nlohmann::json msg)
	{
		{
			std::lock_guard<std::mutex> lock(mutex);
			response = std::move(msg);
			ready = true;
		}
		cv.notify_one();
	}

	nlohmann::json Wait()
	{
		std::unique_lock<std::mutex> lock(mutex);
		cv.wait(lock, [this] { return ready; });
		ready = false; // reset for the next request/response cycle
		return std::move(*response);
	}

private:
	std::mutex mutex;
	std::condition_variable cv;
	bool ready = false;
	std::optional<nlohmann::json> response;
};

};

#endif // !SCS_SIMULATION_AI_RESPONSE_WAITER
