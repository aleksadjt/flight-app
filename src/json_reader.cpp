#include "loaders.hpp"
#include <nlohmann/json.hpp>
#include <string>
#include <stdexcept>
#include <fstream>

namespace flight {
	nlohmann::json read_json(const std::string& path) {
		std::ifstream in(path);
		if (!in) throw std::runtime_error("Invalid file.");
		nlohmann::json j = nlohmann::json::parse(in);
		return j;
	}
}