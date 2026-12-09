#include <resource.hpp>


void Scout::Resource::Init() {

}


void Scout::Resource::LoadFromFile(std::string_view filename) {

}


void Scout::Resource::Destroy() {

}


std::string Scout::Resource::GetName() const {
	return name;
}


Scout::Resource::~Resource() {
	Destroy();
}

