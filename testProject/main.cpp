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
	event.Fire(9);

	return 0;

}
