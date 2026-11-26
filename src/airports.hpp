#pragma once
#include <vector>
#include <string>
#include <unordered_map>

namespace flight {
	class Airports {
	public:
		void add(const std::string& code);
		int index_of(const std::string& code) const;
		const std::string& code_of(int index) const;
		int size() const;
	private:
		std::unordered_map<std::string, int> indexes;
		std::vector<std::string> codes;
	};
	Airports load_airports(const std::string& path);
}