#include "loaders.hpp"
#include "airports.hpp"
#include <stdexcept>
#include <nlohmann/json.hpp>
#include <doctest/doctest.h>

TEST_CASE("File doesn't exist") {
	CHECK_THROWS_AS(flight::load_airports(TEST_DATA_DIR "/doesnt_exist.json"), std::runtime_error);
}
TEST_CASE("Invalid file syntax"){
	CHECK_THROWS_AS(flight::load_airports(TEST_DATA_DIR "/invalid_syntax.json"), nlohmann::json::parse_error);
}
TEST_CASE("File without \"iata\" key") {
	CHECK_THROWS_AS(flight::parse_airports(nlohmann::json::parse(R"({"cities": [{ "isFakeStation": false }]})")), nlohmann::json::out_of_range);
}
TEST_CASE("Load JSON file") {
	flight::Airports airports = flight::load_airports(TEST_DATA_DIR "/airports_valid.json");

	REQUIRE(airports.size() == 4);

	CHECK(airports.index_of("BEG") == 0);
	CHECK(airports.code_of(0) == "BEG");
	CHECK(airports.index_of("MAD") == 1);
	CHECK(airports.code_of(1) == "MAD");
	CHECK(airports.index_of("BGY") == 2);
	CHECK(airports.code_of(2) == "BGY");
	CHECK(airports.index_of("BSL") == 3);
	CHECK(airports.code_of(3) == "BSL");

	CHECK_THROWS_AS(airports.index_of("FAK"), std::out_of_range); //fake station
	CHECK_THROWS_AS(airports.index_of("MLH"), std::out_of_range); //same airport as BSL
}

TEST_CASE("Airport class") {
	flight::Airports airports;
	CHECK(airports.size() == 0);

	airports.add("BEG");
	CHECK(airports.size() == 1);

	airports.add("MAD");
	CHECK(airports.size() == 2);

	airports.add("BEG");
	CHECK(airports.size() == 2);
	CHECK(airports.index_of("BEG") == 0);
	CHECK(airports.index_of("MAD") == 1);

	CHECK(airports.code_of(airports.index_of("BEG")) == "BEG");

	CHECK_THROWS_AS(airports.index_of("ABC"), std::out_of_range);
	CHECK_THROWS_AS(airports.code_of(-1), std::out_of_range);
	CHECK_THROWS_AS(airports.code_of(airports.size()), std::out_of_range);
	CHECK(airports.code_of(airports.size()-1) == "MAD");
}