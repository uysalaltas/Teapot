#pragma once

#include "EventBus.h"
#include <any>
#include <concepts>
#include <string>
#include <utility>

namespace Teapot
{
    class Event : public EventBus
    {
    public:
        explicit Event(std::string eventName)
            : m_eventName(std::move(eventName))
        {
            Provide(m_eventName);
        }

        ~Event() override
        {
            if (m_subscriptionId != 0)
                Unsubscribe(m_subscriptionId);
        }

        virtual void Notify() = 0;

    protected:
        template <typename T>
        void Bind(T& target)
        {
            if (m_subscriptionId != 0)
            {
                Unsubscribe(m_subscriptionId);
            }

            m_subscriptionId = Subscribe([&target](const std::any& payload)
            {
                if (const auto* data = std::any_cast<T>(&payload))
                    target = *data;
            });
        }

        // Returns true if event is published, false if skipped
        template <typename T>
        bool Publish(const T& payload, bool onlyIfChanged = true)
        {
            if (onlyIfChanged && m_hasLastPayload)
            {
                if (const auto* last = std::any_cast<T>(&m_lastPayload))
                {
                    if constexpr (requires (const T& a, const T& b) { { a == b } -> std::convertible_to<bool>; })
                    {
                        if (*last == payload) { return false; }
                    }
                }
            }

            SendEvent(m_eventName, payload);
            m_lastPayload = payload;
            m_hasLastPayload = true;
            return true;
        }

    private:
        std::string m_eventName;
        std::size_t m_subscriptionId{ 0 };

        std::any m_lastPayload{};
        bool m_hasLastPayload{ false };
    };
}