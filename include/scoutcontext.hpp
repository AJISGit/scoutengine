#pragma once
#include <scout.hpp>
#include <lockedinstance.hpp>
#include <instanceptr.hpp>


namespace Scout {

	class Context final {

		private:
		LockedInstance game;

		public:
		Context();

		InstancePtr<LockedInstance> GetGame();

	};

}

