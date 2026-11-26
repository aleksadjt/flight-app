#include <doctest/doctest.h>
#include <stdexcept>
#include "prices.hpp"

TEST_CASE("Prices") {
	CHECK(flight::price_to_euros(12345) == "123.45 eur");
	CHECK(flight::price_to_euros(1205) == "12.05 eur");
	CHECK(flight::price_to_euros(1200) == "12.00 eur");
	CHECK(flight::price_to_euros(150) == "1.50 eur");
	CHECK(flight::price_to_euros(15) == "0.15 eur");
	CHECK(flight::price_to_euros(5) == "0.05 eur");
	CHECK(flight::price_to_euros(0) == "0.00 eur");
	CHECK_THROWS_AS(flight::price_to_euros(-1), std::invalid_argument);
	CHECK_THROWS_AS(flight::price_to_euros(-567), std::invalid_argument);
}