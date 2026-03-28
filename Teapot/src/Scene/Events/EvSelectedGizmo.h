#pragma once

#include "Observer/Event.h"

namespace Teapot
{
    class EvSelectedGizmo : public Event
    {
    public:
        struct Data
        {
            int selectedGizmo{ 7 };
            bool operator==(const Data&) const = default;
        };

        Data data{};

        EvSelectedGizmo() : Event("EvSelectedGizmo")
        {
            Bind(data);
        }

        void Notify() override
        {
            Publish(data);
        }
    };
}