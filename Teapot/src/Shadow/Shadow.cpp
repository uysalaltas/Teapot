#include "Shadow.h"

namespace Teapot
{
	// lookAt builds the camera's side axis as cross(direction, up), which is zero when the two are parallel.
	// Use +Y as up, unless the light points (nearly) straight up or down.
	static glm::vec3 UpVectorFor(const glm::vec3& direction)
	{
		return std::abs(direction.y) > 0.99f ? glm::vec3(0.0f, 0.0f, 1.0f) : glm::vec3(0.0f, 1.0f, 0.0f);
	}

	// The direction sliders can reach (0, 0, 0), and normalising that gives NaN.
	static glm::vec3 SafeNormalize(const glm::vec3& direction)
	{
		return glm::length(direction) > 0.0001f ? glm::normalize(direction) : glm::vec3(0.0f, -1.0f, 0.0f);
	}

	Shadow::Shadow(Shader& shaderDepth)
		: m_shaderDepth(shaderDepth)
	{
		shadowMapping = std::make_unique<ShadowMapping>();
	}

	void Shadow::RenderDirectionalShadow(const glm::vec3& lightDir)
	{
		glm::vec3 direction = SafeNormalize(lightDir);

		// The light has no position, so the camera is placed back along the direction from the
		// scene centre. At 10 units back, the depth range 1 to 20 covers the centre on both sides.
		const glm::vec3 sceneCentre(0.0f);
		m_lightView = glm::lookAt(sceneCentre - direction * 10.0f, sceneCentre, UpVectorFor(direction));
		m_lightProjection = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, 1.0f, 20.0f);

		RenderShadow();
	}

	void Shadow::RenderSpotShadow(const glm::vec3& lightPos, const glm::vec3& lightDir, float outerCutOff)
	{
		glm::vec3 direction = SafeNormalize(lightDir);

		// The camera sits at the light, looks along it, and sees exactly its cone.
		// outerCutOff is the cosine of the cone's half-angle.
		m_lightView = glm::lookAt(lightPos, lightPos + direction, UpVectorFor(direction));
		m_lightProjection = glm::perspective<float>(2.0f * glm::acos(outerCutOff), 1.0f, 2.0f, 50.0f);

		RenderShadow();
	}

	void Shadow::RenderShadow()
	{
		m_lightSpaceMatrix = m_lightProjection * m_lightView;

		shadowMapping->RenderShadow(m_shaderDepth, m_lightSpaceMatrix);
	}
}
