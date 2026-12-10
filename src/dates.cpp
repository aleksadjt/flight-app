#include "dates.hpp"
#include "types.hpp"
#include <stdexcept>
#include <chrono>

namespace flight {
	int date_to_day(Date date, Date start_date) {
		return (std::chrono::local_days(date) - std::chrono::local_days(start_date)).count();
	}
	Date day_to_date(int number_of_days_from_start, Date start_date) {
		return Date(std::chrono::local_days(start_date) + std::chrono::days(number_of_days_from_start));
	}
	int days_between(DateTime start, DateTime end) {
		if(start > end) throw std::invalid_argument("Start date must be before end date.");
		return (std::chrono::floor<std::chrono::days>(end) - std::chrono::floor<std::chrono::days>(start)).count();
	}
	DateTime parse_local_time(const std::string& time, const std::string& format) {
		std::istringstream in{ time };
		DateTime dt;
		in >> std::chrono::parse(format, dt);
		if (in.fail() || in.peek() != std::char_traits<char>::eof()) throw std::runtime_error("Invalid text or format.");
		if (std::vformat("{:" + format + "}", std::make_format_args(dt)) != time) throw std::runtime_error("Impossible date.");
		return dt;
	}
}