#include <doctest/doctest.h>
#include "version.hpp"

TEST_CASE("version is not empty") {
	CHECK_FALSE(flight::version().empty());
}