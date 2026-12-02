#pragma once
#include <vector>


namespace Scout {

	template <typename... ArgTypes>
	class Event {

		public:
		using CallbackType = void (*)(ArgTypes...);

		private:
		std::vector<CallbackType> callbacks;

		public:
		
		void AddCallback(CallbackType callback);
		void Fire(ArgTypes... args);
		

	};


	template <typename... ArgTypes>
	void Event<ArgTypes...>::AddCallback(CallbackType callback) {
		callbacks.push_back(callback);
	}


	template <typename... ArgTypes>
	void Event<ArgTypes...>::Fire(ArgTypes... args) {

		for (CallbackType callback : callbacks) {
			callback(args...);
		}

	}

}

