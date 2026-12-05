#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <scout.hpp>
#include <event.hpp>
#include <scoutcontext.hpp>
#include <window.hpp>
#include <draw.hpp>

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
		-0.5f, -0.5f,
		0.5f, -0.5f,
		0.0f, 0.5f
	});
	Scout::Renderer::VertexAttribute attrib1(0, 2, false, 2 * sizeof(float), 0);
	std::vector<Scout::Renderer::VertexAttribute*> attribs = { &attrib1 };
	Scout::Renderer::VertexArray array(&buffer, nullptr, attribs);

	Scout::Renderer::Shader shader(
			R"(
				#version 330 core
				layout (location = 0) in vec2 position;

				void main() {
					gl_Position = vec4(position, 0.0f, 1.0f);
				}

			)",
			R"(
				#version 330 core
				
				out vec4 color;

				void main() {
					color = vec4(0.0f, 0.0f, 1.0f, 1.0f);
				}
			)"
	);

	shader.setCurrent();

	while (window.isOpen()) {
		window.pollEvents();
		window.clear(0.0f, 0.0f, 0.0f);

		Scout::Renderer::drawVertexArray(array);

		window.present();
	}

	glfwTerminate();

	return 0;

}
