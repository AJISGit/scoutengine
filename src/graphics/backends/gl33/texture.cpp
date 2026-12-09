#include <texture.hpp>



Scout::Renderer::Texture::Texture(unsigned char* data, unsigned int width, unsigned int height, Scout::Renderer::TextureWrapMethod wrapS, Scout::Renderer::TextureWrapMethod wrapT, Scout::Renderer::TextureMinFilter minFilter, Scout::Renderer::TextureMagFilter magFilter, Scout::Renderer::TextureFormat format) {

	this->width = width;
	this->height = height;
	this->wrapS = wrapS;
	this->wrapT = wrapT;
	this->minFilter = minFilter;
	this->magFilter = magFilter;
	this->format = format;

	glGenTextures(1, &id);
	glBindTexture(GL_TEXTURE_2D, id);


	switch (wrapS) {
		
		case Scout::Renderer::TextureWrapMethod::Repeat:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			break;
		case Scout::Renderer::TextureWrapMethod::MirroredRepeat:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
			break;
		case Scout::Renderer::TextureWrapMethod::ClampToEdge:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
			break;

	}


	switch (wrapT) {
		
		case Scout::Renderer::TextureWrapMethod::Repeat:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			break;
		case Scout::Renderer::TextureWrapMethod::MirroredRepeat:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
			break;
		case Scout::Renderer::TextureWrapMethod::ClampToEdge:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
			break;

	}


	switch (minFilter) {

		case Scout::Renderer::TextureMinFilter::Nearest:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			break;
		case Scout::Renderer::TextureMinFilter::Linear:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			break;
		case Scout::Renderer::TextureMinFilter::NearestMipmapNearest:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
			break;
		case Scout::Renderer::TextureMinFilter::NearestMipmapLinear:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_LINEAR);
			break;
		case Scout::Renderer::TextureMinFilter::LinearMipmapLinear:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
			break;
		case Scout::Renderer::TextureMinFilter::LinearMipmapNearest:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
			break;

	}


	switch (magFilter) {

		case Scout::Renderer::TextureMagFilter::Nearest:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
			break;
		case Scout::Renderer::TextureMagFilter::Linear:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			break;

	}

	
	int texInternalFormat;
	unsigned int texFormat;


	switch (format) {

		case Scout::Renderer::TextureFormat::RGB:
			texInternalFormat = GL_RGB;
			texFormat = GL_RGB;
			break;
		case Scout::Renderer::TextureFormat::RGBA:
			texInternalFormat = GL_RGBA;
			texFormat = GL_RGBA;
			break;

	}


	glTexImage2D(GL_TEXTURE_2D, 0, texInternalFormat, width, height, 0, texFormat, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);

}


Scout::Renderer::Texture::~Texture() {
	destroy();
}


void Scout::Renderer::Texture::destroy() {
	if (destroyed) return;
	destroyed = true;
	glDeleteTextures(1, &id);
}


unsigned int Scout::Renderer::Texture::getId() {
	return id;
}


unsigned int Scout::Renderer::Texture::getWidth() {
	return width;
}


unsigned int Scout::Renderer::Texture::getHeight() {
	return height;
}


Scout::Renderer::TextureWrapMethod Scout::Renderer::Texture::getWrapS() {
	return wrapS;
}


Scout::Renderer::TextureWrapMethod Scout::Renderer::Texture::getWrapT() {
	return wrapT;
}


Scout::Renderer::TextureMinFilter Scout::Renderer::Texture::getMinFilter() {
	return minFilter;
}


Scout::Renderer::TextureMagFilter Scout::Renderer::Texture::getMagFilter() {
	return magFilter;
}


Scout::Renderer::TextureFormat Scout::Renderer::Texture::getFormat() {
	return format;
}


void Scout::Renderer::Texture::enable(int index) {
	glActiveTexture(GL_TEXTURE0 + index);
	glBindTexture(GL_TEXTURE_2D, getId());
}

