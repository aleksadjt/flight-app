#pragma once
#include <chrono>

namespace flight {
	using AirportID = int;
	using Date = std::chrono::year_month_day;
	using DateTime = std::chrono::local_time<std::chrono::minutes>;
}