#include "ModelHandler.h"
#include "Model.h"

namespace Teapot
{
	ModelHandler::ModelHandler()
		: light(m_shader, m_shaderDepthBasic)
	{
		modelHandlerName = "Model";
		modelType = ModelType::model;
	}

	void ModelHandler::RunAwake()
	{
		if (light.IsShadowActive())
		{
			// Each shadow camera is built from its light's values as they are this frame.
			for (const auto& directionalLight : light.GetDirectionalLights())
			{
				Shadow& shadow = light.GetShadow(directionalLight.shadowIndex);
				shadow.RenderDirectionalShadow(directionalLight.direction);
				DrawShadowCasters();
				shadow.UnbindShadow();
			}

			for (const auto& spotLight : light.GetSpotLights())
			{
				Shadow& shadow = light.GetShadow(spotLight.shadowIndex);
				shadow.RenderSpotShadow(spotLight.position, spotLight.direction, spotLight.outerCutOff);
				DrawShadowCasters();
				shadow.UnbindShadow();
			}
		}
	}

	void ModelHandler::DrawShadowCasters()
	{
		for (const auto& model : *models)
		{
			m_shaderDepthBasic.SetUniformMat4f("model", model->objModel);
			model->Draw(m_shaderDepthBasic);
		}
	}

	void ModelHandler::DrawModels()
	{
		light.RenderShadow();
		light.RunShader();
		for (const auto& model : *models)
		{
			m_shader.SetUniformMat4f("model", model->objModel);
			m_shader.SetUniform1i("hasTexture", model->hasTexture);
			model->Draw(m_shader);
		}
	}
}
