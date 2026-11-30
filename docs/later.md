# ideas for later

Merge BSL and MLH codes (same airport) on input.

add for input:
minimum number of days per stay
maximum number of days per stay
fixed cities and dates which have to be included

add for output:
For one set of cities, show other possible dates (different dates for the same city set wont be shown because of the city-set-diversity).
Add Ryan air flights.
Add approximate time and price needed to go from the airport to city center.

idea for day counting (instead of night counting): if the arrival flight is late (after 19h, 20h,...) or if the departure flight is early (10h, 11h,...) dont count it as a full day. think of it as real time spent in a new city, dont count the time needed from landing to arriving in the city center. include half days.
New way of counting days:
1) a day without a flight is counted as 1 day
2) a day with an outbound flight departing before 14h is counted as 0 days, if the outbound flight departs before 18h it is counted as 0.5 days, and if it departs later, its counted as 1 day
3) a day with an inbound flight arriving before 14h counts as 1 day, arriving before 20h counts as 0.5 days, otherwise 0 days.

add the estimated arrival time. calculated as: departure time + UTC offset + duration.
UTC offset is taken from the generated table of time zones.
duration is calculated using the haversine formula and the geolocation of airports from wizz_routes.json.

landing and leaving on the same day is possible only if the stay is counted as 1 day.