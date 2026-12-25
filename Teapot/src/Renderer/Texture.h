#pragma once

#include <glad/glad.h>
#include <stb_image.h>
#include <stdexcept>

#include "Shader/Shader.h"
#include <iostream>

namespace Teapot
{
	class Texture
	{
	public:
		GLuint ID{};
		std::string type{};
		std::string path{};
		GLuint unit;

		Texture(const char* filepath, const std::string& texType, GLuint unitType);
		~Texture() { glDeleteTextures(1, &ID); };
		// One owner per GL texture: copying is forbidden, moving hands the id over.
		Texture(const Texture&) = delete;
		Texture& operator=(const Texture&) = delete;
		Texture(Texture&& other) noexcept;
		Texture& operator=(Texture&& other) noexcept;

		void TexUnit(Shader& shader) const;
		bool IsLoaded() const { return ID != 0; }
		void Bind() const;
		void Unbind() const;
		void Delete() const;
	};
}
