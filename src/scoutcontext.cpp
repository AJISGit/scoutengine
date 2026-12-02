#include <scoutcontext.hpp>


Scout::Context::Context() : game("game", Scout::nullinstptr) {

};


Scout::InstancePtr<Scout::LockedInstance> Scout::Context::GetGame() {
	return Scout::InstancePtr<Scout::LockedInstance>(&game);
}

