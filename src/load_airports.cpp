#include "airports.hpp"
#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

namespace flight {
	Airports load_airports(const std::string& path) {
		std::ifstream in(path);
		if (!in) throw std::runtime_error("can't open " + path);
		nlohmann::json j = nlohmann::json::parse(in);
		Airports airports;
		for (const auto& city : j.at("cities")) {
			if (city.at("isFakeStation").get<bool>()) continue;
			std::string code = city.at("iata").get<std::string>();
			if(code != "MLH") airports.add(code);
		}
		return airports;
	}
}