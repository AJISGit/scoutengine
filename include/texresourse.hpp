#pragma once
#include <nlohmann/json.hpp>
#include <resource.hpp>
#include <texture.hpp>


namespace Scout {

	class Texture : public Resource {

		private:
		Scout::Renderer::Texture* texture = nullptr;
		Scout::Renderer::TextureMinFilter GetMinFilter(std::string_view filter) const;
		Scout::Renderer::TextureMagFilter GetMagFilter(std::string_view filter) const;
		Scout::Renderer::TextureWrapMethod GetWrapMethod(std::string_view wrap) const;

		public:
		virtual void Init(unsigned char* data, unsigned int width, unsigned int height, Renderer::TextureWrapMethod wrapS, Renderer::TextureWrapMethod wrapT, Renderer::TextureMinFilter minFilter, Renderer::TextureMagFilter magFilter, Renderer::TextureFormat format);
		virtual void LoadFromFile(std::string_view filename) override;
		virtual void Destroy() override;
		Scout::Renderer::Texture* GetTexture();

	};

}

