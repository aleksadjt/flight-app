#include "dates.hpp"
#include "types.hpp"
#include <chrono>
#include <stdexcept>
#include <doctest/doctest.h>

using namespace std::chrono;

const flight::Date start_date = 2026y/October/19d;

TEST_CASE("Conversion day to date to day for 0-89 days") {
	for (int i = 0; i <= 89; i++) {
		CAPTURE(i);
		CHECK(flight::date_to_day(flight::day_to_date(i, start_date), start_date) == i);
	}
}

TEST_CASE("Day-index to date conversion") {
	CHECK(2026y / October / 19d == flight::day_to_date(0, start_date));
	CHECK(2026y / October / 24d == flight::day_to_date(5, start_date));
	CHECK(2027y / February / 1d == flight::day_to_date(105, start_date));
	CHECK(2028y / February / 29d == flight::day_to_date(498, start_date));
}

TEST_CASE("Date to day-index conversion") {
	CHECK(7 == flight::date_to_day(2026y / October / 26d, start_date));
	CHECK(172 == flight::date_to_day(2027y / April / 9d, start_date));
	CHECK(498 == flight::date_to_day(2028y / February / 29d, start_date));
	CHECK(510 == flight::date_to_day(2028y / March / 12d, start_date));
}

namespace{
	flight::DateTime at(flight::Date ymd, hours h, minutes m) { return local_days{ ymd } + h + m; }
}
TEST_CASE("Counting days between two dates") {
	CHECK(flight::days_between(at(2026y / October / 19d, 12h, 30min), at(2026y / October / 19d, 20h, 45min)) == 0);
	CHECK(flight::days_between(at(2026y / October / 19d, 0h, 0min), at(2026y / October / 19d, 23h, 59min)) == 0);
	CHECK(flight::days_between(at(2026y / October / 19d, 0h, 0min), at(2026y / October / 19d, 0h, 0min)) == 0);
	CHECK(flight::days_between(at(2026y / October / 19d, 23h, 59min), at(2026y / October / 20d, 0h, 0min)) == 1);
	CHECK(flight::days_between(at(2026y / October / 19d, 23h, 59min), at(2026y / October / 20d, 17h, 0min)) == 1);
	CHECK(flight::days_between(at(2026y / December / 31d, 23h, 0min), at(2027y / January / 1d, 1h, 0min)) == 1);
	CHECK(flight::days_between(at(2026y / October / 19d, 12h, 30min), at(2026y / November / 27d, 15h, 0min)) == 39);
	CHECK(flight::days_between(at(2027y / February / 27d, 10h, 0min), at(2027y / March / 1d, 19h, 30min)) == 2);
	CHECK(flight::days_between(at(2028y / February / 27d, 10h, 0min), at(2028y / March / 1d, 19h, 30min)) == 3);

	CHECK_THROWS_AS(flight::days_between(at(2026y / October / 19d, 12h, 30min), at(2026y / April / 10d, 20h, 45min)), std::invalid_argument);
	CHECK_THROWS_AS(flight::days_between(at(2026y / October / 19d, 12h, 0min), at(2026y / October / 19d, 11h, 59min)), std::invalid_argument);
}

TEST_CASE("Parsing local time") {
	CHECK(flight::parse_local_time("2026-11-30T12:59", "%Y-%m-%dT%H:%M") == at(2026y / November / 30d, 12h, 59min));
	CHECK(flight::parse_local_time("2026-11-30T12:59", "%FT%R") == at(2026y / November / 30d, 12h, 59min));
	CHECK(flight::parse_local_time("2026-11-30T23:59", "%Y-%m-%dT%H:%M") == at(2026y / November / 30d, 23h, 59min));
	CHECK(flight::parse_local_time("2026-11-30T00:00", "%Y-%m-%dT%H:%M") == at(2026y / November / 30d, 0h, 0min));

	CHECK_THROWS_AS(flight::parse_local_time("2026-11-30T12:99", "%Y-%m-%dT%H:%M"), std::runtime_error);
	CHECK_THROWS_AS(flight::parse_local_time("2026-11-31T12:00", "%Y-%m-%dT%H:%M"), std::runtime_error);
	CHECK_THROWS_AS(flight::parse_local_time("2026-18-25T12:00", "%Y-%m-%dT%H:%M"), std::runtime_error);
	CHECK_THROWS_AS(flight::parse_local_time("2026-10-25T12:00xyz", "%Y-%m-%dT%H:%M"), std::runtime_error);

	CHECK_THROWS_AS(flight::parse_local_time("2027-02-29T12:00", "%Y-%m-%dT%H:%M"), std::runtime_error);
	CHECK(flight::parse_local_time("2028-02-29T12:00", "%Y-%m-%dT%H:%M") == at(2028y / February / 29d, 12h, 0min));

	CHECK_THROWS_AS(flight::parse_local_time("2026-10-25T12:00", ""), std::runtime_error);
	CHECK_THROWS_AS(flight::parse_local_time("2026-10-25T12:00", "garbage"), std::runtime_error);

	CHECK_THROWS_AS(flight::parse_local_time("2026-10-25T12:00", "%Y-%m-%d %H:%M"), std::runtime_error);
	CHECK_THROWS_AS(flight::parse_local_time("2026-10-25T12:00", "%Y-%m-%dT%H"), std::runtime_error);
	CHECK_THROWS_AS(flight::parse_local_time("2026-10-25T12:00", "%Y:%m:%dT%H-%M"), std::runtime_error);
}