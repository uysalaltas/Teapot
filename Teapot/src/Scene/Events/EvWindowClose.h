#pragma once

#include "Observer/Event.h"

namespace Teapot
{
    struct WindowCloseData {};

    class EvWindowClose : public Event<WindowCloseData> {};
}
