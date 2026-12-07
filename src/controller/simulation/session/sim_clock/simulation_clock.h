#ifndef SCS_SIMULATION_CLOCK
#define SCS_SIMULATION_CLOCK

#include <chrono>

namespace SCS
{

class SimulationClock
{
public:
	using TimeStamp = std::chrono::system_clock::time_point;
	using Milliseconds = std::chrono::milliseconds;

	SimulationClock(const size_t maxSimTimeMs, const size_t simIntervalMs)
		: maxSimTime{ Milliseconds(maxSimTimeMs) }, simInterval{ Milliseconds(simIntervalMs) }
	{}

	static TimeStamp getTimeStamp() noexcept
	{
		return std::chrono::system_clock::now();
	}

	void updateTimeStamp() noexcept
	{
		auto current = getTimeStamp();
		const auto delta = std::chrono::duration_cast<Milliseconds>(current - lastTimeStamp);
		currentInterval += delta;
		lastTimeStamp = current;
	}

	void saveTimeStamp(const TimeStamp toSave) noexcept
	{
		lastTimeStamp = toSave;
	}

	bool shouldRunSim() noexcept
	{
		if (currentInterval >= simInterval && not hasReachedMaxSimTime())
		{
			currentInterval = Milliseconds::zero();
			return true;
		}

		return false;
	}

	bool hasReachedMaxSimTime() const noexcept
	{
		const auto delta = std::chrono::duration_cast<Milliseconds>(lastTimeStamp - initialTimeStamp).count();
		
		return delta >= maxSimTime.count();
	}

private:
	TimeStamp initialTimeStamp = getTimeStamp();
	TimeStamp lastTimeStamp = getTimeStamp();
	Milliseconds maxSimTime;
	Milliseconds simInterval;
	Milliseconds currentInterval = Milliseconds::zero();
};

};

#endif // !SCS_SIMULATION_CLOCK