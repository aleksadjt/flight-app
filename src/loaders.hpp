#pragma once
#include "airports.hpp"
#include "flight.hpp"
#include <nlohmann/json.hpp>
#include <string>

namespace flight {
	nlohmann::json read_json(const std::string& path);

	Airports load_airports(const std::string& path);
	Airports parse_airports(const nlohmann::json& j);

	std::vector<Flight> load_flights(const std::string& path, const Airports& airports);
	std::vector<Flight> parse_flights(nlohmann::json j, const Airports& airports);
}