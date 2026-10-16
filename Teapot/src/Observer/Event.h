#pragma once

#include <functional>
#include <memory>
#include <mutex>
#include <type_traits>
#include <vector>

namespace Teapot
{
    // One lock for the whole bus. Recursive so a callback may publish, subscribe or destroy
    // an event on the same thread; a single lock means two threads can never deadlock
    // each other through events. Never destroyed: events can die during static destruction.
    inline std::recursive_mutex& EventMutex()
    {
        static auto* mutex = new std::recursive_mutex();
        return *mutex;
    }

    // Base class for all events. Define an event as a data struct plus a one-line class:
    //
    //     struct WindowCloseData {};
    //     class EvWindowClose : public Event<WindowCloseData> {};
    //
    // Rules:
    // - All instances of Event<TData> share one channel. Publish() on any instance calls every
    //   callback subscribed through any instance, immediately, on the calling thread.
    // - An instance's callbacks are removed in its destructor. After the destructor returns,
    //   they never run again, on any thread.
    // - Declare an event member after the members its callbacks use, so it unsubscribes first.
    // - Each event needs its own data struct, because the struct type identifies the event.
    template <typename TData>
    class Event
    {
        static_assert(std::is_class_v<TData>, "Event data must be a struct; its type identifies the event.");

    public:
        using Data = TData;
        using Callback = std::function<void(const TData&)>;

        Event() = default;
        Event(const Event&) = delete;             // callbacks are tied to this instance
        Event& operator=(const Event&) = delete;

        ~Event()
        {
            std::scoped_lock lock(EventMutex());
            auto& subscribers = Subscribers();
            for (const auto& subscriber : subscribers)
            {
                // A Publish further up this thread's stack may still hold it; this stops it running.
                if (subscriber->owner == this) { subscriber->owner = nullptr; }
            }
            std::erase_if(subscribers, [](const auto& subscriber) { return subscriber->owner == nullptr; });
        }

        void Subscribe(Callback callback)
        {
            std::scoped_lock lock(EventMutex());
            Subscribers().push_back(std::make_shared<Subscriber>(Subscriber{ this, std::move(callback) }));
        }

        void Publish(const TData& data) const
        {
            std::scoped_lock lock(EventMutex());
            const auto subscribers = Subscribers(); // copy: callbacks may subscribe or unsubscribe meanwhile
            for (const auto& subscriber : subscribers)
            {
                if (subscriber->owner) { subscriber->callback(data); }
            }
        }

    private:
        struct Subscriber
        {
            const Event* owner;
            Callback callback;
        };

        static std::vector<std::shared_ptr<Subscriber>>& Subscribers()
        {
            static auto* subscribers = new std::vector<std::shared_ptr<Subscriber>>(); // never destroyed, see EventMutex
            return *subscribers;
        }
    };
}
