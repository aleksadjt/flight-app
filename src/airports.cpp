#include "airports.hpp"
#include "types.hpp"

namespace flight {
	AirportID Airports::index_of(const std::string& code) const {
		return indexes.at(code);
	}
	const std::string& Airports::code_of(AirportID index) const {
		return codes.at(index);
	}
	void Airports::add(const std::string& code) {
		if (!indexes.contains(code)) {
			AirportID new_index = size();
			codes.push_back(code);
			indexes[code] = new_index;
		}
	}
	int Airports::size() const{
		return static_cast<int>(codes.size());
	}
	bool Airports::contains(const std::string& code) const{
		return indexes.contains(code);
	}
}