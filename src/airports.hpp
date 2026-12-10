#pragma once
#include "types.hpp"
#include <vector>
#include <string>
#include <unordered_map>

namespace flight {
	class Airports {
	public:
		void add(const std::string& code);
		AirportID index_of(const std::string& code) const;
		const std::string& code_of(AirportID index) const;
		int size() const;
		bool contains(const std::string& code) const;
	private:
		std::unordered_map<std::string, AirportID> indexes;
		std::vector<std::string> codes;
	};
}