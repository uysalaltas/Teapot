#pragma once

#include "ShadowMapping.h"
#include "Models/Model/Model.h"
#include <glm/glm.hpp>

namespace Teapot
{
	class Shadow
	{
	public:
		explicit Shadow(Shader& shaderDepth);

		// The light's values are passed in every frame; the shadow keeps no link to the light.
		// Directional light: parallel rays and no position, so only a direction.
		void RenderDirectionalShadow(const glm::vec3& lightDir);
		// Spot light: sits at a point and lights a cone.
		void RenderSpotShadow(const glm::vec3& lightPos, const glm::vec3& lightDir, float outerCutOff);

		inline void BindShadow(unsigned int textureUnit) const { shadowMapping->BindTexture(textureUnit); };
		inline void UnbindShadow() const { shadowMapping->UnbindFrameBuffer(); };

		inline glm::mat4 GetLightSpaceMatrix() const { return m_lightSpaceMatrix; };
		std::unique_ptr<ShadowMapping> shadowMapping;

	private:
		void RenderShadow();

		// Owned by ModelHandler; the shadow only uses it.
		Shader& m_shaderDepth;

		glm::mat4 m_lightProjection;
		glm::mat4 m_lightView;
		glm::mat4 m_lightSpaceMatrix;
	};
}
