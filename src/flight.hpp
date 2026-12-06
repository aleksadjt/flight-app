#pragma once
#include "dates.hpp"
#include "airports.hpp"
#include <stdexcept>
#include <string>
#include <vector>

namespace flight {
	using AirportID = int;
	struct Flight {
		AirportID from;
		AirportID to;
		DateTime departure;
		int price;
	};
}