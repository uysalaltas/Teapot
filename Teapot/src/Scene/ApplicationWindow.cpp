#include "ApplicationWindow.h"
#include "SceneContext.h"

#include <cstdint>

namespace Teapot
{
    static bool s_GLFWInitialized = false;

    ApplicationWindow::ApplicationWindow(WindowProps& props) :
        m_windowData(props)
    {
        Init();
        m_EvGizmoSettings.Subscribe([this](const GizmoSettingsData& data) { m_gizmoSettings = data; });
    }

    ApplicationWindow::~ApplicationWindow()
    {
        Shutdown();
    }

    void ApplicationWindow::Init()
    {
        if (!s_GLFWInitialized && glfwInit())
        {
            s_GLFWInitialized = true;
        }

        glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
#ifdef TEA_PLATFORM_WINDOWS
#elif TEA_PLATFORM_LINUX
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#endif
        m_window = glfwCreateWindow((int)m_windowData.Width, (int)m_windowData.Height, m_windowData.Title.c_str(), nullptr, nullptr);
        glfwMakeContextCurrent(m_window);
        glfwSetWindowUserPointer(m_window, &m_windowData);

        // GLFW takes a plain function, so no captures; a temporary event publishes on the shared channel
        glfwSetWindowCloseCallback(m_window, [](GLFWwindow*) { EvWindowClose{}.Publish({}); });

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            std::cout << "Failed to initialize GLAD" << std::endl;
        }

        const char* glsl_version = "#version 410";
        ImGui::CreateContext();
        ImGui::StyleColorsDark();

        ImGuiIO& io = ImGui::GetIO(); (void)io;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;       // Enable Keyboard Controls
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;           // Enable Docking
        //io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;         // Enable Multi-Viewport / Platform Windows

        ImGui_ImplGlfw_InitForOpenGL(m_window, true);
        ImGui_ImplOpenGL3_Init(glsl_version);
    }

    void ApplicationWindow::OnFistUpdate()
    {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus |
            ImGuiWindowFlags_NoBackground;

        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->Pos);
        ImGui::SetNextWindowSize(viewport->Size);
        ImGui::SetNextWindowViewport(viewport->ID);

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::Begin("InvisibleWindow", nullptr, windowFlags);
        ImGui::PopStyleVar(3);

        ImGuiID dockSpaceId = ImGui::GetID("InvisibleWindowDockSpace");

        ImGui::DockSpace(dockSpaceId, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_PassthruCentralNode);
        ImGui::End();

        ImGuizmo::SetOrthographic(false);
        ImGuizmo::BeginFrame();

        //sceneBuffer->Bind();

        glClearColor
        (
            m_windowData.BackgroundColor.x,
            m_windowData.BackgroundColor.y, 
            m_windowData.BackgroundColor.z, 
            m_windowData.BackgroundColor.w
        );
        glClear(GL_COLOR_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);
    }

    void ApplicationWindow::OnLastUpdate()
    {
        if (ImGui::Begin("Scene"))
        {
            const ImVec2 available = ImGui::GetContentRegionAvail();
            if (available.x >= 1.0f && available.y >= 1.0f)
            {
                const auto width = static_cast<unsigned int>(available.x);
                const auto height = static_cast<unsigned int>(available.y);
                if (width != m_windowData.Width || height != m_windowData.Height)
                {
                    m_windowData.Width = width;
                    m_windowData.Height = height;
                    m_EvViewportResized.Publish({ .width = width, .height = height });
                }

                if (ImGui::BeginChild("GameRender"))
                {
                    const auto texture = static_cast<std::uintptr_t>(sceneBuffer->GetFrameTexture());
                    ImGui::Image(
                        reinterpret_cast<ImTextureID>(texture),
                        ImGui::GetContentRegionAvail(),
                        ImVec2(0, 1),
                        ImVec2(1, 0)
                    );
                    RenderGizmo();
                }
                ImGui::EndChild();
            }
        }
        ImGui::End();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwPollEvents();
        glfwSwapBuffers(m_window);
    }

    void ApplicationWindow::UpdateViewport()
    {
        sceneBuffer->RescaleFrameBuffer(m_windowData.Width, m_windowData.Height);
        glViewport(0, 0, m_windowData.Width, m_windowData.Height);
        glClearColor
        (
            m_windowData.BackgroundColor.x,
            m_windowData.BackgroundColor.y,
            m_windowData.BackgroundColor.z,
            m_windowData.BackgroundColor.w
        );
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void ApplicationWindow::RenderSceneOnImGuiWindow()
    {
        sceneBuffer = std::make_unique<Teapot::FrameBuffer>(m_windowData.Width, m_windowData.Height);
    }

    void ApplicationWindow::RenderGizmo()
    {
        auto selected = ModelManager::GetSelectedModel();
        if (m_gizmoSettings.active && selected)
        {
            ImGuizmo::SetDrawlist();
            ImGuizmo::SetRect(ImGui::GetWindowPos().x, ImGui::GetWindowPos().y, static_cast<float>(m_windowData.Width), static_cast<float>(m_windowData.Height));
            ImGuizmo::Manipulate(
                glm::value_ptr(Teapot::SceneContext::Get().GetCamera().GetViewMatrix()),
                glm::value_ptr(Teapot::SceneContext::Get().GetCamera().GetProjMatrix()),
                m_gizmoSettings.operation,
                ImGuizmo::MODE::WORLD,
                glm::value_ptr(ModelManager::GetSelectedModel()->objModel),
                nullptr,
                snap
            );

            float viewManipulateRight = ImGui::GetWindowPos().x + ImGui::GetContentRegionAvail().x;
            float viewManipulateTop = ImGui::GetWindowPos().y;

            ImGuizmo::ViewManipulate(glm::value_ptr(Teapot::SceneContext::Get().GetCamera().GetViewMatrix()), 1.0f, ImVec2(viewManipulateRight - 128, viewManipulateTop), ImVec2(128, 128), 0x10101010);

            if (ImGuizmo::IsUsing())
            {
                DecomposeMtx(
                    selected->objModel,
                    selected->objTranslation,
                    selected->objRotation,
                    selected->objScale
                );
            }
        }
    }

    void ApplicationWindow::DecomposeMtx(const glm::mat4& m, glm::vec3& pos, glm::vec3& rot, glm::vec3& scale) const
    {
        pos = m[3];
        for (int i = 0; i < 3; i++)
            scale[i] = glm::length(glm::vec3(m[i]));
        const glm::mat3 rotMtx(
            glm::vec3(m[0]) / scale[0],
            glm::vec3(m[1]) / scale[1],
            glm::vec3(m[2]) / scale[2]);

        auto rotQuat = glm::quat_cast(rotMtx);
        rot = glm::degrees(glm::eulerAngles(rotQuat));
    }

    void ApplicationWindow::Shutdown()
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();

        glfwDestroyWindow(m_window);
    }
}
