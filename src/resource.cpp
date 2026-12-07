#include <resource.hpp>


void Scout::Resource::Init() {

}


void Scout::Resource::LoadFromFile(std::string_view filename) {

}


void Scout::Resource::Destroy() {

}


Scout::Resource::~Resource() {
	Destroy();
}

