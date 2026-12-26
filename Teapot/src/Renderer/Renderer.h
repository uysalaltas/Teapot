#pragma once
#include <glad/glad.h>
#include <iostream>
#include <memory>

#include "VertexArray.h"
#include "IndexBuffer.h"
#include "Shader/Shader.h"
#include "Texture.h"

namespace Teapot
{
	class Renderer
	{
	public:
		Renderer(
			std::vector<Teapot::Vertex>&& vertices,
			std::vector<GLuint>&& indices, 
			std::vector<Teapot::Texture>&& textures,
			const glm::vec3& baseColor = glm::vec3(1.0f)
		);

		void Clear() const;
		void DrawShape(uint8_t renderType) const;
		void DrawTriangle(Teapot::Shader& shader) const;
		void DrawGeometry() const;
		void PushTexture(Texture&& texture);

	private:
		std::vector<Teapot::Vertex> mv_vertices;
		std::vector<GLuint> mv_indices;
		std::vector<Teapot::Texture> mv_textures;
		glm::vec3 m_baseColor;
		bool m_hasDiffuseMap{};

		VertexArray m_va;
		std::unique_ptr<Teapot::VertexBuffer> mp_vb;
		std::unique_ptr<Teapot::IndexBuffer> mp_ib;
	};
}
