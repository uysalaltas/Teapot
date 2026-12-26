#pragma once

#include "Observer/Event.h"

namespace Teapot
{
    struct ViewportResizedData
    {
        unsigned int width{};
        unsigned int height{};
    };

    class EvViewportResized : public Event<ViewportResizedData> {};
}
