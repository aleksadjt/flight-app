#include "loaders.hpp"
#include "airports.hpp"
#include <nlohmann/json.hpp>

namespace flight {
	Airports load_airports(const std::string& path) {
		return parse_airports(read_json(path));
	}
	Airports parse_airports(const nlohmann::json& j) {
		Airports airports;
		for (const auto& city : j.at("cities")) {
			if (city.at("isFakeStation").get<bool>()) continue;
			std::string code = city.at("iata").get<std::string>();
			if (code != "MLH") airports.add(code);
		}
		return airports;
	}
}