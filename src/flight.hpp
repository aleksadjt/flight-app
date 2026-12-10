#pragma once
#include "types.hpp"

namespace flight {
	struct Flight {
		AirportID from;
		AirportID to;
		DateTime departure;
		int price;
	};
}