#pragma once
#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>

namespace Teapot
{
	class IndexBuffer
	{
	public:
		explicit IndexBuffer(const std::vector<GLuint>& indices);
		~IndexBuffer();
		IndexBuffer(const IndexBuffer&) = delete;
		IndexBuffer& operator=(const IndexBuffer&) = delete;
		void Bind() const;
		void Unbind() const;

	private:
		unsigned int m_rendererID;
	};
}
