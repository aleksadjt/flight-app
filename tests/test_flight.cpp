#include "flight.hpp"
#include "airports.hpp"
#include "loaders.hpp"
#include <doctest/doctest.h>
#include <nlohmann/json.hpp>
#include <vector>
#include <chrono>
#include <stdexcept>

using namespace nlohmann::literals;

namespace {
	flight::Airports get_airports() {
		return flight::load_airports(TEST_DATA_DIR "/airports_valid.json");
	}
}

TEST_CASE("Load flights") {
	using namespace std::chrono;
	flight::Airports airports = get_airports();
	REQUIRE(airports.size() == 4);
	std::vector<flight::Flight>flights = flight::load_flights(TEST_DATA_DIR "/flights_valid.json", airports);
	REQUIRE(flights.size() == 5);
	CHECK(flights[0].from == 0); // code_of("BEG");
	CHECK(flights[0].to == 2); // code_of("BGY");
	CHECK(flights[0].departure == local_days(2026y / October / 19d) + 18h + 25min);
	CHECK(flights[0].price == 1500);
}

TEST_CASE("File doesn't exist.") {
	CHECK_THROWS_AS(flight::load_flights(TEST_DATA_DIR "/doesnt_exist.json", get_airports()), std::runtime_error);
}

TEST_CASE("Missing or null values.") {
	//valid
	std::vector<flight::Flight> f = flight::parse_flights(R"({"flights":[{"from": "BEG","to": "BGY","departure_time": "2026-10-19T18:25","price_cents": 1500}]})"_json, get_airports());
	REQUIRE(f.size() == 1);

	//missing
	CHECK_THROWS_AS(flight::parse_flights(R"({"flights":[{"to": "BGY","departure_time": "2026-10-19T18:25","price_cents": 1500}]})"_json, get_airports()), std::runtime_error);
	CHECK_THROWS_AS(flight::parse_flights(R"({"flights":[{"from": "BEG","departure_time": "2026-10-19T18:25","price_cents": 1500}]})"_json, get_airports()), std::runtime_error);
	CHECK_THROWS_AS(flight::parse_flights(R"({"flights":[{"from": "BEG","to": "BGY","price_cents": 1500}]})"_json, get_airports()), std::runtime_error);
	CHECK_THROWS_AS(flight::parse_flights(R"({"flights":[{"from": "BEG","to": "BGY","departure_time": "2026-10-19T18:25"}]})"_json, get_airports()), std::runtime_error);

	//null
	CHECK_THROWS_AS(flight::parse_flights(R"({"flights":[{"from": null,"to": "BGY","departure_time": "2026-10-19T18:25","price_cents": 1500}]})"_json, get_airports()), std::runtime_error);
	CHECK_THROWS_AS(flight::parse_flights(R"({"flights":[{"from": "BEG","to": "BGY","departure_time": null,"price_cents": 1500}]})"_json, get_airports()), std::runtime_error);
}


TEST_CASE("Negative price") {
	CHECK_THROWS_AS(flight::parse_flights(R"({"flights":[{"from": "BEG","to": "BGY","departure_time": "2026-10-19T18:25","price_cents": -2000}]})"_json, get_airports()), std::runtime_error);
}

TEST_CASE("Price is decimal") {
	CHECK_THROWS_AS(flight::parse_flights(R"({"flights":[{"from": "BEG","to": "BGY","departure_time": "2026-10-19T18:25","price_cents": 15.25}]})"_json, get_airports()), std::runtime_error);
}

TEST_CASE("Same departure and arrival airports") {
	CHECK_THROWS_AS(flight::parse_flights(R"({"flights":[{"from": "BEG","to": "BEG","departure_time": "2026-10-19T18:25","price_cents": 1500}]})"_json, get_airports()), std::runtime_error);
}

TEST_CASE("Unknown airport") {
	CHECK_THROWS_AS(flight::parse_flights(R"({"flights":[{"from": "ABC","to": "BEG","departure_time": "2026-10-19T18:25","price_cents": 1500}]})"_json, get_airports()), std::runtime_error);
	CHECK_THROWS_AS(flight::parse_flights(R"({"flights":[{"from": "BEG","to": "XYZ","departure_time": "2026-10-19T18:25","price_cents": 1500}]})"_json, get_airports()), std::runtime_error);
}

TEST_CASE("Bad time format") {
	CHECK_THROWS_AS(flight::parse_flights(R"({"flights":[{"from": "BEG","to": "BGY","departure_time": "garbage","price_cents": 1500}]})"_json, get_airports()), std::runtime_error);
}

TEST_CASE("Missing \"flights\" key") {
	CHECK_THROWS_AS(flight::parse_flights(R"({"missing_key":[{"from": "BEG","to": "BGY","departure_time": "2026-10-19T18:25","price_cents": 1500}]})"_json, get_airports()), std::runtime_error);
}

TEST_CASE("Empty flights vector") {
	std::vector<flight::Flight> f = flight::parse_flights(R"({"flights":[]})"_json, get_airports());
	CHECK(f.size() == 0);
}