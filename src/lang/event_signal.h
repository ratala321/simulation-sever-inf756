#ifndef SCS_LANG_EVENT_SIGNAL
#define SCS_LANG_EVENT_SIGNAL

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <functional>
#include <list>
#include <memory>
#include <mutex>
#include <vector>

namespace SCS::Lang
{

class EventSignalListener
{
public:
	using Id = uint32_t;
	using DisconnectFunc = std::function<void(Id)>;

	virtual ~EventSignalListener()
	{
		for (auto& d : disconnecters)
		{
			d(id);
		}
	}

	void addDisconnecter(DisconnectFunc toAdd)
	{
		disconnecters.push_back(toAdd);
	}

	Id getId() const noexcept { return id; }

private:
	constinit static inline std::atomic<Id> nextId = 0;

	std::vector<DisconnectFunc> disconnecters;

	Id id = ++nextId;
};

/// <summary>
/// Responsible for keeping track of node's callback.
///
/// It is at the core of the observer pattern in the engine.
/// </summary>
/// <typeparam name="...Params">Parameters of the callback being called when the signal is emitted. </typeparam>
template <class... Params>
class EventSignal : public std::enable_shared_from_this<EventSignal<Params...>>
{
public:
	/// <summary>
	/// Defines the signature of the callback.
	///
	/// For example, a button has an EventSignal when it is pressed.
	/// When emitted, it gives the position of the click to the callback.
	//	Thus, Params would be the class of the Position.
	/// </summary>
	using Callback = std::function<void(Params...)>;
	using Signal = std::pair<EventSignalListener::Id, Callback>;

public:
	EventSignal() = default;
	~EventSignal() = default;
	EventSignal(const EventSignal&) = delete;
	EventSignal& operator=(const EventSignal&) = delete;
	EventSignal(EventSignal&&) = delete;
	EventSignal& operator=(EventSignal&&) = delete;

	/// <summary>
	/// Registers a callback to be called when the signal is emitted.
	/// </summary>
	/// <param name="connecter">The node connecting to the signal.</param>
	/// <param name="">The callback to call when the signal is emitted.</param>
	void connect(EventSignalListener& connecter, Callback&& callback)
	{
		std::scoped_lock _(usingObservers);

		std::weak_ptr<EventSignal<Params...>> selfWeakPtr = this->weak_from_this();
		connecter.addDisconnecter([signal = selfWeakPtr, &connecter]
			(const EventSignalListener::Id disconnecterId) -> void {
				if (auto s = signal.lock())
				{
					s->disconnect(disconnecterId);
				}
			}
		);

		observers.push_back({ connecter.getId(), callback });
	}

	/// <summary>
	/// Disconnects the callback registered by the disconnecter.
	/// </summary>
	/// <param name="toDisconnect">The NodeId of the disconnecter.</param>
	void disconnect(const EventSignalListener::Id& disconnecter)
	{
		std::scoped_lock _(usingObservers);

		auto it = std::remove_if(std::begin(observers), std::end(observers),
			[&disconnecter](const Signal& signal) { return signal.first == disconnecter; }
		);

		if (it != std::end(observers))
		{
			observers.erase(it);
		}
	}

	/// <summary>
	/// Calls all connected callbacks.
	/// </summary>
	void emit(Params&... args)
	{
		std::scoped_lock _(usingObservers);

		for (auto it = observers.begin(); it != observers.end(); ++it)
		{
			it->second(args...);
		}
	}

	size_t getObserversNumbers() const noexcept { return observers.size(); }

private:
	std::mutex usingObservers;
	std::list<Signal> observers;
};

};

#endif // !SCS_LANG_EVENT_SIGNAL
