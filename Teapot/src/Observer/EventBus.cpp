#include "EventBus.h"
#include <iostream>

namespace Teapot
{
    EventBus::EventBus() {}

    std::size_t EventBus::Subscribe(const EventCallback& observerFunction)
    {
        std::cout << "Subscribing to event: " << m_EventName << std::endl;
        const std::size_t id = s_nextId++;
        s_observers.push_back({ id, m_EventName, observerFunction });
        return id;
    }

    void EventBus::Unsubscribe(std::size_t id)
    {
        std::cout << "Unsubscribing observer with ID: " << id << std::endl;
        s_observers.erase(
            std::remove_if(
                s_observers.begin(),
                s_observers.end(),
                [id](const ObserverData& data) { return data.id == id; }),
            s_observers.end()
        );
    }

    void EventBus::SendEvent(const std::string& eventName, const std::any& payload) const
    {
        for (const auto& observer : s_observers)
        {
            if (observer.eventName == eventName && observer.observerFunction)
            {
                std::cout << "Notifying observer with ID: " << observer.id << " for event: " << eventName << std::endl;
                observer.observerFunction(payload);
            }
        }
    }
}