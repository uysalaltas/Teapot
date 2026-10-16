#pragma once
#include <imgui.h>
#include <format>
#include <functional>

#include "Teapot/Window.h"
#include "Models/ModelManager.h"
#include "Scene/SceneContext.h"
#include "ShapeGenerator/ShapeFactory.h"
#include "Models/ModelHandlerInterface.h"
#include "Scene/Events/EvGizmoSettings.h"

#include <ImGuizmo.h>

namespace Teapot
{
    class WindowControlUI
    {
    public:
        WindowControlUI() = default;

        inline void ActivateGizmos(const bool activate) { m_gizmoActive = activate; PublishGizmoSettings(); }
        inline void UIBegin(const char* sectionName) const { ImGui::Begin(sectionName, nullptr, 0); }
        inline void UIEnd() const { ImGui::End(); }
        inline void UICreateButton(const std::string& buttonName, const std::function<void()>& callback) const
        { 
            ImGui::Dummy(ImVec2(0.0f, 10.0f));
            if (ImGui::Button(buttonName.c_str())) { callback(); } 
        }

        void UIGizmos();
        void UIFocusToObject() const;
        void UIShape(
            std::shared_ptr<Teapot::ModelHandlerInterface> handler1 = nullptr,
            std::shared_ptr<Teapot::ModelHandlerInterface> handler2 = nullptr) const;

    private:
        void CreateShapeButton(
            std::shared_ptr<Teapot::ModelHandlerInterface> handler,
            const Shapes::ShapeObjects& selectedType,
            const glm::vec3& shapeColor) const;
        void PublishGizmoSettings() const;

        bool m_gizmoActive{ false };
        int m_selectedGizmo{ ImGuizmo::OPERATION::TRANSLATE };
        Teapot::EvGizmoSettings m_EvGizmoSettings;
    };
}