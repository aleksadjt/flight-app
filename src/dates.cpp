#include "dates.hpp"
#include <chrono>

namespace flight {
	int date_to_day(Date date, Date start_date) {
		return (std::chrono::sys_days(date) - std::chrono::sys_days(start_date)).count();
	}
	Date day_to_date(int number_of_days_from_start, Date start_date) {
		return Date(std::chrono::sys_days(start_date) + std::chrono::days(number_of_days_from_start));
	}
}
// TESTOVI SLEDECI