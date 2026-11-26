#include "prices.hpp"
#include <stdexcept>
#include <string>

namespace flight {
	std::string price_to_euros(int price) {
		if (price < 0) throw std::invalid_argument("Price can't be negative.");
		std::string cents = std::to_string(price % 100);
		if (cents.length() == 1) cents = "0" + cents;
		return std::to_string(price / 100) + "." + cents + " eur";
	}
}