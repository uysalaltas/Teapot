#pragma once
#include <algorithm>
#include <any>
#include <cstddef>
#include <functional>
#include <string>
#include <vector>


namespace Teapot
{
    class EventBus
    {
    public:
        using EventCallback = std::function<void(const std::any&)>;

        struct ObserverData
        {
            std::size_t id{};
            std::string eventName{};
            EventCallback observerFunction{};
        };

        EventBus();
        virtual ~EventBus() = default;

        virtual void Provide(const std::string& eventName) { m_EventName = eventName; }
        virtual std::size_t Subscribe(const EventCallback& observerFunction);
        virtual void Unsubscribe(std::size_t id);

    protected:
        void SendEvent(const std::string& eventName, const std::any& payload) const;

        std::string m_EventName{};

        inline static std::vector<ObserverData> s_observers{};
        inline static std::size_t s_nextId{1};
    };
}