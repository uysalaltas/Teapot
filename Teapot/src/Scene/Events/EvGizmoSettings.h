#pragma once

#include "Observer/Event.h"
#include <ImGuizmo.h>

namespace Teapot
{
    struct GizmoSettingsData
    {
        bool active{ false };
        ImGuizmo::OPERATION operation{ ImGuizmo::TRANSLATE };
    };

    class EvGizmoSettings : public Event<GizmoSettingsData> {};
}
