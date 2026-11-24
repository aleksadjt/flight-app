#include <chrono>
namespace flight {
	using Date = std::chrono::year_month_day;
	int date_to_day(Date date, Date start_date);
	Date day_to_date(int number_of_days_from_start, Date start_date);
}
	