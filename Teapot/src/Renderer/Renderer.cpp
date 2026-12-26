#include "Renderer.h"
#include <glm/gtx/string_cast.hpp>

namespace Teapot
{
	Renderer::Renderer(
		std::vector<Teapot::Vertex>&& vertices, 
		std::vector<GLuint>&& indices, 
		std::vector<Teapot::Texture>&& textures,
		const glm::vec3& baseColor
	)
		: mv_vertices(std::move(vertices))
		, mv_indices(std::move(indices))
		, mv_textures(std::move(textures))
		, m_baseColor(baseColor)
	{
		for (const auto& texture : mv_textures)
		{
			if (texture.type == "material.diffuse" && texture.IsLoaded())
			{
				m_hasDiffuseMap = true;
				break;
			}
		}

		m_va.Bind();

		mp_vb = std::make_unique<Teapot::VertexBuffer>(mv_vertices);
		mp_ib = std::make_unique<Teapot::IndexBuffer>(mv_indices);

		m_va.AddBuffer(*mp_vb, 0, 3, sizeof(Teapot::Vertex), nullptr);
		m_va.AddBuffer(*mp_vb, 1, 3, sizeof(Teapot::Vertex), (void*)offsetof(Teapot::Vertex, color));
		m_va.AddBuffer(*mp_vb, 2, 3, sizeof(Teapot::Vertex), (void*)offsetof(Teapot::Vertex, normal));
		m_va.AddBuffer(*mp_vb, 3, 2, sizeof(Teapot::Vertex), (void*)offsetof(Teapot::Vertex, texUV));
		//va.AddBuffer(*vb, 4, 3, sizeof(Vertex), (void*)offsetof(Vertex, tangent));
		//va.AddBuffer(*vb, 5, 3, sizeof(Vertex), (void*)offsetof(Vertex, bitangent));
		//va.AddBuffer(*vb, 6, 4, sizeof(Vertex), (void*)offsetof(Vertex, m_BoneIDs));
		//va.AddBuffer(*vb, 7, 4, sizeof(Vertex), (void*)offsetof(Vertex, m_Weights));

		m_va.Unbind();
		mp_vb->Unbind();
		mp_ib->Unbind();
	}

	void Renderer::Clear() const
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void Renderer::DrawShape(uint8_t renderType) const
	{
		m_va.Bind();
		//shader.Bind();

		if (renderType == 0)
		{
			glDrawElements(GL_LINES, (GLsizei)mv_indices.size(), GL_UNSIGNED_INT, nullptr);
		}
		else if (renderType == 1)
		{
			glDrawElements(GL_TRIANGLES, (GLsizei)mv_indices.size(), GL_UNSIGNED_INT, nullptr);
		}
	}

	void Renderer::DrawTriangle(Teapot::Shader& shader) const
	{
		shader.SetUniformVec3f("material.baseColor", m_baseColor);
		shader.SetUniform1i("material.hasDiffuseMap", m_hasDiffuseMap);

		for (const auto& texture : mv_textures)
		{
			if (!texture.IsLoaded())
				continue;

			texture.Bind();
			texture.TexUnit(shader);
		}

		DrawGeometry();

		for (const auto& texture : mv_textures)
		{
			if (texture.IsLoaded())
				texture.Unbind();
		}
	}

	void Renderer::DrawGeometry() const
	{
		m_va.Bind();
		glDrawElements(GL_TRIANGLES, (GLsizei)mv_indices.size(), GL_UNSIGNED_INT, nullptr);
	}

	void Renderer::PushTexture(Texture&& texture)
	{
		mv_textures.push_back(std::move(texture));
		const auto& added = mv_textures.back();
		if (added.type == "material.diffuse" && added.IsLoaded())
			m_hasDiffuseMap = true;
	}

}
