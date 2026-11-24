# idea

select cities you would travel to, a time period, minimum and maximum number of days for the whole trip. The app lists possible trips in groups, sorted by price. Each group varies by number of stops, dates, set of cities, etc.

## input:
starting city
ending city
set of candidate cities
beginning of selected time period
ending of selected time period
maximum number of stops
minimum duration of the trip
maximum duration of the trip

## output:
List of trips containing the date and price for each flight. Separate trips by number of stops and show 5 cheapest per number of stops. Wizz air only.

## constraints:

C - number of candidate cities
K - maximum number of stops
T - time period
t_min - minimum trip duration
t_max - maximum trip duration

C <= 20
1 <= K <=5
1 <= T <= 90
t_min >= 1
t_max <= 30
t_min <= t_max
t_min <= duration <= t_max
duration = arrival date at end city - departure date at start city
T = ending - beginning + 1

## rules:

- you cant visit a city two times (different airports from the same city are considered a same city)
- minimum of one stop per trip
- number of nights = (departure date - arrival date), minimum 1 night per stop.
- only the cheapest trip for a group of cities is shown
- prices are integers as cents (converted from local currency to EUR)
- starting and ending cities are not counted as stops and cant be visited during the trip
- every flight must depart and arrive in the selected time period, inclusive
- order of trips with equal price is decided by:
	1) earlier departure
	2) longer trip duration
	3) alphabetical order of airport codes in visit order
	4) earlier date, flight by flight (used in choosing which trip should be shown)
- the solver uses the cheapest flight per route per date
- flights outside the time window are ignored
- any input that breaks constraints is rejected

## decisions:
- duration is counted in nights, not in days: easier, unambiguous.
- number of nights per city is minimum 1: no layovers, every stop is a city you spend some time in
- each flight departs and arrives on the same day, no overnight flights