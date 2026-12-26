#pragma once
#include "VertexBuffer.h"
#include <vector>
#include <glad/glad.h>


namespace Teapot
{
	class VertexArray {
	public:
		VertexArray();
		~VertexArray();
		VertexArray(const VertexArray&) = delete;
		VertexArray& operator=(const VertexArray&) = delete;

		void AddBuffer(const VertexBuffer& vb, GLuint layout, GLuint numComponents, GLsizeiptr stride, const void* offset) const;
		void Bind() const;
		void Unbind() const;
	private:
		unsigned int m_rendererID;
	};
}