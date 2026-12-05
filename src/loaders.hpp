#include "airports.hpp"
#include <nlohmann/json.hpp>
#include <string>

namespace flight {
	nlohmann::json read_json(const std::string& path);

	Airports load_airports(const std::string& path);
	Airports parse_airports(const nlohmann::json& j);
}