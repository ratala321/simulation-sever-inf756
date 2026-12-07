#ifndef SCS_SIMULATION_CLOCK
#define SCS_SIMULATION_CLOCK

#include <chrono>
#include <cstddef>

namespace SCS
{

class SimulationClock
{
public:
	using Clock = std::chrono::steady_clock;
	using TimeStamp = Clock::time_point;
	using Milliseconds = std::chrono::milliseconds;

	SimulationClock(const std::size_t maxSimTimeMs, const std::size_t simIntervalMs)
		: maxSimTime{ Milliseconds(maxSimTimeMs) }
		, simInterval{ Milliseconds(simIntervalMs) }
	{
		reset();
	}

	static TimeStamp getTimeStamp() noexcept
	{
		return Clock::now();
	}

	void reset() noexcept
	{
		const auto now = getTimeStamp();
		initialTimeStamp = now;
		lastTimeStamp = now;
		currentInterval = Milliseconds::zero();
	}

	void updateTimeStamp() noexcept
	{
		const auto current = getTimeStamp();
		if (current > lastTimeStamp)
		{
			const auto delta = std::chrono::duration_cast<Milliseconds>(current - lastTimeStamp);
			currentInterval += delta;
			lastTimeStamp = current;
		}
	}

	bool shouldRunSim() noexcept
	{
		if (hasReachedMaxSimTime() || simInterval <= Milliseconds::zero())
		{
			return false;
		}

		if (currentInterval >= simInterval)
		{
			currentInterval -= simInterval;
			return true;
		}

		return false;
	}

	bool hasReachedMaxSimTime() const noexcept
	{
		const auto elapsed = std::chrono::duration_cast<Milliseconds>(lastTimeStamp - initialTimeStamp);
		return elapsed >= maxSimTime;
	}

	Milliseconds elapsedSimTime() const noexcept
	{
		return std::chrono::duration_cast<Milliseconds>(lastTimeStamp - initialTimeStamp);
	}

private:
	TimeStamp initialTimeStamp{};
	TimeStamp lastTimeStamp{};
	Milliseconds maxSimTime{ Milliseconds::zero() };
	Milliseconds simInterval{ Milliseconds::zero() };
	Milliseconds currentInterval{ Milliseconds::zero() };
};

};

#endif // !SCS_SIMULATION_CLOCK