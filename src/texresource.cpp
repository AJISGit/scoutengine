#include <texresourse.hpp>
#include <fstream>
#include <stb_image.h>


void Scout::Texture::Init(unsigned char* data, unsigned int width, unsigned int height, Renderer::TextureWrapMethod wrapS, Renderer::TextureWrapMethod wrapT, Renderer::TextureMinFilter minFilter, Renderer::TextureMagFilter magFilter, Renderer::TextureFormat format) { 

	texture = new Scout::Renderer::Texture(data, width, height, wrapS, wrapT, minFilter, magFilter, format);

}


Scout::Renderer::TextureMinFilter Scout::Texture::GetMinFilter(std::string_view filter) const {

	if (filter == "Linear") {
		return Scout::Renderer::TextureMinFilter::Linear;
	} else if (filter == "LinearMipmapLinear") {
		return Scout::Renderer::TextureMinFilter::LinearMipmapLinear;
	} else if (filter == "LinearMipmapNearest") {
		return Scout::Renderer::TextureMinFilter::LinearMipmapNearest;
	} else if (filter == "Nearest") {
		return Scout::Renderer::TextureMinFilter::Nearest;
	} else if (filter == "NearestMipmapLinear") {
		return Scout::Renderer::TextureMinFilter::NearestMipmapLinear;
	} else if (filter == "NearestMipmapNearest") {
		return Scout::Renderer::TextureMinFilter::NearestMipmapNearest;
	}
	return Scout::Renderer::TextureMinFilter::Nearest;

}


Scout::Renderer::TextureMagFilter Scout::Texture::GetMagFilter(std::string_view filter) const {
	if (filter == "Linear") {
		return Scout::Renderer::TextureMagFilter::Linear;
	} else if (filter == "Nearest") {
		return Scout::Renderer::TextureMagFilter::Nearest;
	}
	return Scout::Renderer::TextureMagFilter::Nearest;
}	


Scout::Renderer::TextureWrapMethod Scout::Texture::GetWrapMethod(std::string_view wrap) const {

	if (wrap == "Repeat") {
		return Scout::Renderer::TextureWrapMethod::Repeat;
	} else if (wrap == "MirroredRepeat") {
		return Scout::Renderer::TextureWrapMethod::MirroredRepeat;
	} else if (wrap == "ClampToEdge") {
		return Scout::Renderer::TextureWrapMethod::ClampToEdge;
	}
	return Scout::Renderer::TextureWrapMethod::Repeat;
	
}


void Scout::Texture::LoadFromFile(std::string_view filename) {

	std::ifstream file(filename.data());
	nlohmann::json jsonData = nlohmann::json::parse(file);
	name = jsonData["name"];
	std::string imgName = jsonData["image"];
	Scout::Renderer::TextureWrapMethod wrapS = GetWrapMethod(jsonData["wrapS"].get<std::string>());
	Scout::Renderer::TextureWrapMethod wrapT = GetWrapMethod(jsonData["wrapT"].get<std::string>());
	Scout::Renderer::TextureMinFilter minFilter = GetMinFilter(jsonData["minFilter"].get<std::string>());
	Scout::Renderer::TextureMagFilter magFilter = GetMagFilter(jsonData["magFilter"].get<std::string>());
	Scout::Renderer::TextureFormat format;
	std::string formatName = jsonData["format"];
	if (formatName == "RGB") {
		format = Scout::Renderer::TextureFormat::RGB;
	} else {
		format = Scout::Renderer::TextureFormat::RGBA;
	}

	unsigned char* imageData = nullptr;
	int width, height, channels;
	stbi_set_flip_vertically_on_load(true);
	imageData = stbi_load(imgName.c_str(), &width, &height, &channels, 0);
	Init(imageData, width, height, wrapS, wrapT, minFilter, magFilter, format);
	stbi_image_free(imageData);

}


Scout::Renderer::Texture* Scout::Texture::GetTexture() {
	return texture;
}


void Scout::Texture::Destroy() {

	if (texture != nullptr) {
		delete texture;
		texture = nullptr;
	}

}

