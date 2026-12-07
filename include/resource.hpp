#pragma once
#include <string_view>


namespace Scout {

	class Resource {

		public:
		virtual void Init();
		virtual void LoadFromFile(std::string_view filename);
		virtual void Destroy();
		virtual ~Resource();

	};

}

