#include <chrono>

namespace flight {
	using Date = std::chrono::year_month_day;
	using DateTime = std::chrono::local_time<std::chrono::minutes>;
	int date_to_day(Date date, Date start_date);
	Date day_to_date(int number_of_days_from_start, Date start_date);
	int days_between(DateTime start, DateTime end);
	DateTime parse_local_time(const std::string& time, const std::string& format);
}
	