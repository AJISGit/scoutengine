#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <scout.hpp>
#include <event.hpp>
#include <scoutcontext.hpp>
#include <window.hpp>
#include <draw.hpp>
#include <texresourse.hpp>

#include <instanceptr.hpp>
#include <lockedinstance.hpp>

#include <texture.hpp>
#include <stb_image.h>
#include <iostream>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>



void Callback(int arg) {
	std::cout << arg << '\n';
}


int main() {

	glfwInit();
	srand(time(nullptr));

	Scout::Context context;
	Scout::InstancePtr<Scout::LockedInstance> game = context.GetGame();
	Scout::BasicInstPtr childptr1 = Scout::newInstance<Scout::Instance>("ChildInst", game);
	Scout::BasicInstPtr childptr2 = Scout::newInstance<Scout::Instance>("ChildInst2", game);


	std::cout << game->getName() << '\n';

	std::cout << "---------------\n";
	for (Scout::BasicInstPtr child : game->getChildren()) {
		std::cout << child->getName() << '\n';
	}

	Scout::Event<int> event;
	event.AddCallback(Callback);
	event.Fire(std::rand() % 1000);

	Scout::Window window("Test Project", 800, 600);

	Scout::Renderer::VertexBuffer buffer({
		// pos, 		uv
		-0.5f, 0.5f, 	0.0f, 1.0f,// top left
		0.5f, 0.5f,		1.0f, 1.0f,// top right
		-0.5f, -0.5f,	0.0f, 0.0f, // bottom left
		0.5f, -0.5f,	1.0f, 0.0f // botom right
	});
	Scout::Renderer::ElementBuffer elementBuffer({
		2, 3, 1,
		1, 0, 2
	});
	Scout::Renderer::VertexAttribute attrib1(0, 2, false, sizeof(float) * 4, 0);
	Scout::Renderer::VertexAttribute attrib2(1, 2, false, sizeof(float) * 4, sizeof(float) * 2);
	std::vector<Scout::Renderer::VertexAttribute*> attribs = { &attrib1, &attrib2 };
	Scout::Renderer::VertexArray array(&buffer, &elementBuffer, attribs);

	Scout::Renderer::Shader shader(
			R"(
				#version 330 core
				layout (location = 0) in vec2 position;
				layout (location = 1) in vec2 attribUv;
				out vec2 uv;

				void main() {
					gl_Position = vec4(position, 0.0f, 1.0f);
					uv = attribUv;
				}

			)",
			R"(
				#version 330 core

				uniform sampler2D tex;
				
				in vec2 uv;
				out vec4 color;

				void main() {
					color = texture(tex, uv);
				}
			)"
	);

	shader.setCurrent();

	Scout::Texture texresource;
	texresource.LoadFromFile("ignore/testtex.json");
	Scout::Renderer::Texture* tex = texresource.GetTexture();
	tex->enable(0);

	while (window.isOpen()) {
		window.pollEvents();
		window.clear(0.0f, 0.0f, 0.0f);

		shader.setUniform("tex", 0);
		Scout::Renderer::drawElements(array);

		window.present();
	}

	glfwTerminate();

	return 0;

}
