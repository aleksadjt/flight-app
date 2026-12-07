# flight-app

A multi-city trip finder for Wizz Air flights, written in C++.

You select a start city, a set of candidate cities, an end city, a time period, a maximum number of stops, and a minimum and maximum trip length. It lists the cheapest trips, grouped by number of stops. It shows the 5 cheapest for each stop count, with one trip per set of cities. The full rules are in docs/spec.md.


## Requirements

- A C++20 compiler (developed with MSVC / Visual Studio)
- CMake 3.20 or newer
- CMake downloads the dependencies itself:
  - [nlohmann/json](https://github.com/nlohmann/json) 3.12.0
  - [doctest](https://github.com/doctest/doctest) 2.4.12


## Project layout

- src/      flight_core library and the flight-app executable
- tests/    doctest tests (flight_tests), small fixtures in tests/data/
- data/     wizz_routes.json, a snapshot of the Wizz Air route network (asset/map, 26.11.2026)
- docs/     spec.md (problem rules), tests.md (hand-checked cases), later.md (ideas for later)


## Flight input format (JSON)

```
{
  "flights": [
    { "from": "BEG", "to": "BGY", "departure_time": "2026-10-19T18:25", "price_cents": 1500 }
  ]
}
```

## Decisions

- A trip's length is counted in nights. For now, departure and arrival times are the same.
- Wizz Air's grouped airports (marked "isFakeStation", for example "LON") are skipped. MLH is merged into BSL because they are the same airport.
- Airport codes become integer indexes when loaded. The algorithm only works with indexes.
