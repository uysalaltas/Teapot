#pragma once

#include "Shader/Shader.h"
#include "Shadow/Shadow.h"
#include "Scene/SceneContext.h"

#include <imgui.h>
#include <functional>
#include <format>

namespace Teapot
{
	struct DirectionalLight
	{
		glm::vec3 direction{ 0.5f, -0.4f, -0.4f };
		glm::vec3 ambient  { 0.3f };
		glm::vec3 diffuse  { 0.3f };
		glm::vec3 specular { 0.1f };
		int shadowIndex{ -1 }; // position in Light's shadow list, set when the light is created
	};

	struct PointLight
	{
		glm::vec3 position{ 0.0f, 0.0f, 1.0f };
		glm::vec3 ambient { 0.05f};
		glm::vec3 diffuse { 0.8f };
		glm::vec3 specular{ 1.0f };
		float constant { 1.0f   };
		float linear   { 0.09f  };
		float quadratic{ 0.032f };
	};

	struct SpotLight
	{
		glm::vec3 position { 0.0f, 0.0f, 5.0f };
		glm::vec3 direction{ 0.0f, -1.0f, 0.0f};
		glm::vec3 ambient  { 0.3f };
		glm::vec3 diffuse  { 0.3f };
		glm::vec3 specular { 0.1f };
		float constant   { 1.0f   };
		float linear     { 0.09f  };
		float quadratic  { 0.032f };
		float cutOff     { glm::cos(glm::radians(12.5f)) };
		float outerCutOff{ glm::cos(glm::radians(15.0f)) };
		int shadowIndex{ -1 }; // position in Light's shadow list, set when the light is created
	};

	class Light
	{
	public:
		Light(Teapot::Shader& shader, Teapot::Shader& shaderDepthBasic);
		void RunShader();

		inline int GetShadowID() const { return mv_shadows[m_selectedShadowMap]->shadowMapping->GetShadowMapTexture(); }
		inline void ActivateShadow(bool activateShadow) { m_activateShadow = activateShadow;  }
		inline bool IsShadowActive() const { return m_activateShadow; }

		inline const std::vector<Teapot::DirectionalLight>& GetDirectionalLights() const { return mv_directionalLights; }
		inline const std::vector<Teapot::SpotLight>& GetSpotLights() const { return mv_spotLights; }
		inline Shadow& GetShadow(int shadowIndex) { return *mv_shadows[shadowIndex]; }

		void CreateDirectionalLight(const DirectionalLight& directionalLight);
		void CreateSpotLight(const SpotLight& spotLight);
		void CreatePointLight(const PointLight& pointLight);
		
		bool RenderShadow();
		
		void UIModifyDirectionLight();
		void UIModifyPointLight();
		void UIModifySpotLight();
		void UIRenderShadowMap();

	private:
		int m_selectedShadowMap{};
		bool m_activateShadow{};

		Teapot::Shader& m_shader;
		Teapot::Shader& m_shaderDepthBasic;

		std::vector<std::unique_ptr<Teapot::Shadow>> mv_shadows;

		std::vector<Teapot::DirectionalLight> mv_directionalLights;
		std::vector<Teapot::PointLight> mv_pointLights;
		std::vector<Teapot::SpotLight> mv_spotLights;
	};
}