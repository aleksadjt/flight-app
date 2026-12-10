#include "flight.hpp"
#include "airports.hpp"
#include "dates.hpp"
#include "loaders.hpp"
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

namespace flight {
	std::vector<Flight> load_flights(const std::string& path, const Airports& airports) {
		return parse_flights(read_json(path), airports);
	}
	std::vector<Flight> parse_flights(nlohmann::json j, const Airports& airports) {
		std::string format = "%Y-%m-%dT%H:%M";
		std::vector<Flight> flights;
		if (!j.contains("flights")) throw std::runtime_error("Flights key missing.");
		for (const auto& item : j.at("flights")) {
			if (!item.contains("from") || !item.contains("to") || !item.contains("departure_time") || !item.contains("price_cents")
				|| item.at("from").is_null() || item.at("to").is_null() || item.at("departure_time").is_null() || item.at("price_cents").is_null())
				throw std::runtime_error("Missing value.");
			std::string from = item.at("from").get<std::string>();
			std::string to = item.at("to").get<std::string>();
			if (from == "MLH") from = "BSL"; // BSL and MLH are the same airport
			if (to == "MLH") to = "BSL";
			if (!airports.contains(from))
				throw std::runtime_error("Airport code doesn't exist: " + from);
			if (!airports.contains(to))
				throw std::runtime_error("Airport code doesn't exist: " + to);
			Flight f{
				.from = airports.index_of(from),
				.to = airports.index_of(to),
				.departure = parse_local_time(item.at("departure_time").get<std::string>(), format),
				.price = item.at("price_cents").get<int>()
			};
			if (f.price < 0) throw std::runtime_error("Price can't be negative.");
			if (f.from == f.to) throw std::runtime_error("Flight can't depart and arrive in the same city.");
			if (!item.at("price_cents").is_number_integer()) throw std::runtime_error("Price must be an integer.");
			flights.push_back(f);
		}
		return flights;
	}
}