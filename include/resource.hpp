#pragma once
#include <string_view>
#include <string>


namespace Scout {

	class Resource {

		protected:
		std::string name = "";

		public:
		virtual void Init();
		virtual void LoadFromFile(std::string_view filename);
		virtual void Destroy();
		std::string GetName() const;
		virtual ~Resource();

	};

}

