#pragma once

#include <iostream>
#include <glad/glad.h>
#include <glm/glm.hpp>

namespace Teapot
{
	class FrameBuffer
	{
	public:
		FrameBuffer(int width, int height);
		~FrameBuffer();
		FrameBuffer(const FrameBuffer&) = delete;
		FrameBuffer& operator=(const FrameBuffer&) = delete;
		unsigned int GetFrameTexture() const;
		void RescaleFrameBuffer(int width, int height);
		void Bind() const;
		void Unbind() const;
	private:
		unsigned int m_fbo;
		unsigned int m_texture;
		unsigned int m_rbo;
		int m_width;
		int m_height;
	};
}