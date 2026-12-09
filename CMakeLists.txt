cmake_minimum_required(VERSION 3.24)

project(scoutengine VERSION 0.1 LANGUAGES C CXX)


add_subdirectory(deps/glfw deps/glfw/build)
add_subdirectory(deps/glm deps/glm/build)
add_subdirectory(deps/nlohmann-json deps/nlohmann-json/build)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED On)

add_library(

	scout STATIC
	
	include/KHR/khrplatform.h
	include/glad/glad.h

	include/stb_image.h


	include/event.hpp
	include/scout.hpp
	include/scoutcontext.hpp
	include/platformtype.hpp
	include/scoutconfig.hpp
	include/clear.hpp
	include/keys.hpp
	include/window.hpp
	include/gl33context.hpp
	include/graphicscontext.hpp
	include/vertexbuffer.hpp
	include/elementbuffer.hpp
	include/vertexarray.hpp
	include/vertexattrib.hpp
	include/texture.hpp
	include/shader.hpp
	include/draw.hpp
	include/resource.hpp
	include/texresourse.hpp
	include/instance.hpp
	include/instanceptr.hpp
	include/lockedinstance.hpp

	src/glad.c

	src/stb_image.cpp
	
	src/platformtype.cpp
	src/scoutcontext.cpp
	src/clear.cpp
	src/window.cpp
	src/gl33context.cpp
	src/graphicscontext.cpp
	src/vertexbuffer.cpp
	src/elementbuffer.cpp
	src/vertexarray.cpp
	src/vertexattrib.cpp
	src/texture.cpp
	src/shader.cpp
	src/draw.cpp
	src/resource.cpp
	src/texresource.cpp
	src/instance.cpp
	src/lockedinstance.cpp

)

target_include_directories(scout PUBLIC "include")

target_link_libraries(scout PUBLIC glfw)
target_link_libraries(scout PUBLIC glm)
target_link_libraries(scout PUBLIC nlohmann_json::nlohmann_json)

add_executable(

	scoutengine

	src/main.cpp

)


target_include_directories(scoutengine PUBLIC include)

target_link_libraries(scoutengine PUBLIC scout)
target_link_libraries(scoutengine PUBLIC glfw)
target_link_libraries(scoutengine PUBLIC glm)

add_executable(

	testproject

	testProject/main.cpp

)


target_include_directories(testproject PUBLIC include)

target_link_libraries(testproject PUBLIC scout)
target_link_libraries(testproject PUBLIC glfw)
target_link_libraries(testproject PUBLIC glm)
