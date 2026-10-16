#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>
#include <vector>

#include "Teapot/Input.h"
#include "Teapot/KeyMacros.h"
#include "Scene/Events/EvViewportResized.h"


namespace Teapot
{
    class Camera
    {
    public:

        Camera(const glm::vec3& eye, const glm::vec3& lookat, const glm::vec3& upVector, unsigned int width, unsigned int height)
            : m_eye(eye)
            , m_lookAt(lookat)
            , m_upVector(upVector)
            , m_width(width)
            , m_height(height)
        {
            UpdateViewMatrix();
            UpdateProjMatrix();

            m_EvViewportResized.Subscribe([this](const ViewportResizedData& data)
            {
                m_width = data.width;
                m_height = data.height;
                UpdateProjMatrix();
            });
        }

        glm::mat4x4& GetViewMatrix() { return m_viewMatrix; }
        glm::mat4x4& GetProjMatrix() { return m_projMatrix; }
        glm::vec3 GetEye() const { return m_eye; }
        glm::vec3 GetUpVector() const { return m_upVector; }
        glm::vec3 GetLookAt() const { return m_lookAt; }
        glm::vec3 GetViewDir() const { return -glm::transpose(m_viewMatrix)[2]; }
        glm::vec3 GetRightVector() const { return glm::transpose(m_viewMatrix)[0]; }
        float GetFOV() const { return m_fov; }

        void ActivateArcballCamera()
        {
            if (Input::IsMouseButtonPressed(KeyMacros::TEA_MOUSE_RIGHT))
            {
                if (m_firstMouseClick)
                {
                    m_lastMousePosRightClick.x = Input::GetMouseX();
                    m_lastMousePosRightClick.y = Input::GetMouseY();
                    m_firstMouseClick = false;
                }

                ArcBallCamera((m_lastMousePosRightClick.x - Input::GetMouseX()), (m_lastMousePosRightClick.y - Input::GetMouseY()));
                m_lastMousePosRightClick.x = Input::GetMouseX();
                m_lastMousePosRightClick.y = Input::GetMouseY();
            }
            else
            {
                m_firstMouseClick = true;
            }
        }

        void ActivatePanCamera()
        {
            if (Input::IsMouseButtonPressed(KeyMacros::TEA_MOUSE_MIDDLE))
            {
                if (m_firstRightMouseClick)
                {
                    m_lastMousePosRightClick.x = Input::GetMouseX();
                    m_lastMousePosRightClick.y = Input::GetMouseY();
                    m_firstRightMouseClick = false;
                }

                PanCamera((Input::GetMouseX() - m_lastMousePosRightClick.x), (m_lastMousePosRightClick.y - Input::GetMouseY()));
                m_lastMousePosRightClick.x = Input::GetMouseX();
                m_lastMousePosRightClick.y = Input::GetMouseY();
            }
            else
            {
                m_firstRightMouseClick = true;
            }
        }

        void ActivateFreeMovement()
        {
            if (Input::IsKeyPressed(KeyMacros::TEA_KEY_W))
            {
                auto result = CalculateMovementVector(true);
                m_eye -= result;
                m_lookAt -= result;
            }
            if (Input::IsKeyPressed(KeyMacros::TEA_KEY_S))
            {
                auto result = CalculateMovementVector(true);
                m_eye += result;
                m_lookAt += result;
            }
            if (Input::IsKeyPressed(KeyMacros::TEA_KEY_A))
            {
                auto result = CalculateMovementVector(false);
                m_eye -= result;
                m_lookAt -= result;
            }
            if (Input::IsKeyPressed(KeyMacros::TEA_KEY_D))
            {
                auto result = CalculateMovementVector(false);
                m_eye += result;
                m_lookAt += result;
            }

            UpdateViewMatrix();
        }

        void ActivateZoomCamera()
        {
            if (Input::IsKeyPressed(KeyMacros::TEA_KEY_Q))
            {
                auto cameraFront = glm::normalize(m_lookAt - m_eye);
                auto result = cameraFront * m_freeCameraSpeed; // Camera Up
                m_eye -= result;
            }
            if (Input::IsKeyPressed(KeyMacros::TEA_KEY_E))
            {
                auto cameraFront = glm::normalize(m_lookAt - m_eye);
                auto result = cameraFront * m_freeCameraSpeed; // Camera Up
                m_eye += result;
            }
        }

        void SetFOV(float fov)
        {
            m_fov = fov;
            UpdateProjMatrix();
        }

        void SetFreeCameraMovementSpeed(float cameraSpeed)
        {
            m_freeCameraSpeed = cameraSpeed;
        }

        void UpdateViewMatrix()
        {
            m_viewMatrix = glm::lookAt(m_eye, m_lookAt, m_upVector);
        }

        void UpdateProjMatrix()
        {
            m_projMatrix = glm::perspective(glm::radians(m_fov), (float) m_width / m_height, 0.1f, 200.0f * 20);
        }

        void SetCameraView(const glm::vec3& eye, const glm::vec3& lookat, const glm::vec3& up)
        {
            m_eye = eye;
            m_lookAt = lookat;
            m_upVector = up;
            UpdateViewMatrix();
        }

        void SetLookAt(const glm::vec3& lookat)
        {
            m_lookAt = lookat;
            UpdateViewMatrix();
        }

    private:
        glm::mat4x4 m_viewMatrix{};
        glm::mat4x4 m_projMatrix{};
        glm::vec3 m_eye{};                // Camera position in 3D
        glm::vec3 m_lookAt{};             // Point that the camera is looking at
        glm::vec3 m_upVector{};           // Orientation of the camera
        unsigned int m_width;
        unsigned int m_height;
        float m_fov = 45;
        float m_yaw = 0.0f;
        float m_pitch = 0.0f;

        float m_freeCameraSpeed = 0.1f;

        bool m_firstMouseClick;
        bool m_firstRightMouseClick;
        glm::vec2 m_lastMousePosRightClick{0.0};

        Teapot::EvViewportResized m_EvViewportResized;

    private:
        void ArcBallCamera(float deltaX, float deltaY)
        {
            glm::vec4 position(GetEye().x, GetEye().y, GetEye().z, 1);
            glm::vec4 pivot(GetLookAt().x, GetLookAt().y, GetLookAt().z, 1);
            float deltaAngleX = (2 * glm::pi<float>() / m_width);
            float deltaAngleY = (glm::pi<float>() / m_height);
            float xAngle = deltaX * deltaAngleX;
            float yAngle = deltaY * deltaAngleY;

            float cosAngle = glm::dot(GetViewDir(), m_upVector);
            if (cosAngle * glm::sign(yAngle) > 0.99f)
                yAngle = 0;

            glm::mat4x4 rotationMatrixX(1.0f);
            rotationMatrixX = glm::rotate(rotationMatrixX, xAngle, m_upVector);
            position = (rotationMatrixX * (position - pivot)) + pivot;

            glm::mat4x4 rotationMatrixY(1.0f);
            rotationMatrixY = glm::rotate(rotationMatrixY, yAngle, GetRightVector());
            glm::vec3 finalPosition = (rotationMatrixY * (position - pivot)) + pivot;

            SetCameraView(finalPosition, GetLookAt(), m_upVector);
        }

        void PanCamera(float deltaX, float deltaY)
        {
            deltaX *= 0.05f;
            deltaY *= 0.05f;
            glm::vec3 cameraFront = glm::normalize(m_lookAt - m_eye);
            glm::vec3 right = glm::normalize(glm::cross(cameraFront, m_upVector));
            glm::vec3 up = glm::normalize(m_upVector);
            m_eye -= deltaX * right + deltaY * up;
            m_lookAt -= deltaX * right + deltaY * up;

            UpdateViewMatrix();
        }

        void ProcessMouseScroll(float yoffset)
        {
            m_fov -= yoffset;
            if (m_fov < 0.1f)
                m_fov = 0.1f;
            if (m_fov > 90.0f)
                m_fov = 90.0f;
        }

        glm::vec3 CalculateMovementVector(bool isVertical) const{
            auto cameraFront = glm::normalize(m_lookAt - m_eye);
            if (isVertical) {
                auto right = glm::normalize(glm::cross(m_upVector, cameraFront));
                return glm::normalize(glm::cross(right, cameraFront)) * m_freeCameraSpeed;
                
            }
            return glm::normalize(glm::cross(cameraFront, m_upVector)) * m_freeCameraSpeed;
        }

    };
}
