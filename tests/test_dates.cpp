#include "dates.hpp"
#include <chrono>
#include <doctest/doctest.h>

using namespace std::chrono;
const flight::Date start_date = flight::Date(2026y, October, 19d);

TEST_CASE("Conversion day to date to day for 0-89 days") {
	for (int i = 0; i <= 89; i++) {
		CAPTURE(i);
		CHECK(flight::date_to_day(flight::day_to_date(i, start_date), start_date) == 0);
	}
}
TEST_CASE("Day-index to date conversion") {
	CHECK(flight::Date(2026y, October, 19d) == flight::day_to_date(0, start_date));
	CHECK(flight::Date(2026y, October, 24d) == flight::day_to_date(5, start_date));
	CHECK(flight::Date(2027y, February, 1d) == flight::day_to_date(105, start_date));
	CHECK(flight::Date(2028y, February, 29d) == flight::day_to_date(498, start_date));
}

TEST_CASE("Date to day-index conversion") {
	CHECK(7 == flight::date_to_day(flight::Date(2026y, October, 26d), start_date));
	CHECK(172 == flight::date_to_day(flight::Date(2027y, April, 9d), start_date));
	CHECK(498 == flight::date_to_day(flight::Date(2028y, February, 29d), start_date));
	CHECK(510 == flight::date_to_day(flight::Date(2028y, March, 12d), start_date));
}
