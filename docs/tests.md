# tests

## test 1

BEG FCO 19.10.2026. 15e
FCO MAD 21.10.2026. 22e
FCO ORY 22.10.2026. 18e
BEG BGY 23.10.2026. 20e
FCO MAD 23.10.2026. 15e
BEG MAD 25.10.2026. 40e
ORY MAD 26.10.2026. 10e
BGY FCO 27.10.2026. 15e
BGY MAD 28.10.2026. 60e
BGY MAD 29.10.2026. 15e
MAD BEG 30.10.2026. 50e
FCO BEG 31.10.2026. 25e

starting city: BEG
ending city: BEG
cities: FCO, MAD, ORY, BGY
maximum number of stops: 3
beggining: 19.10.2026.
ending: 31.10.2026.
minimum duration: 1
maximum duration: 12

output (ordered by number of stops and price):
1: BEG FCO BEG = 40
1: BEG MAD BEG = 90
2: BEG BGY FCO BEG = 60
2: BEG FCO MAD BEG = 80
2: BEG BGY MAD BEG = 85
3: BEG FCO ORY MAD BEG = 93

must not appear:
2: BEG FCO MAD BEG = 87 (ignored, because there is a cheaper option for same cities)
2: BEG BGY MAD BEG = 130 (ignored)


## test2:

BEG FCO 19.10.2026. 15e
FCO MAD 21.10.2026. 22e
FCO ORY 22.10.2026. 18e
BEG BGY 23.10.2026. 20e
FCO MAD 23.10.2026. 15e
BEG MAD 25.10.2026. 40e
ORY MAD 26.10.2026. 10e
BGY FCO 27.10.2026. 15e
BGY MAD 28.10.2026. 60e
BGY MAD 29.10.2026. 15e
MAD BEG 30.10.2026. 50e
FCO BEG 31.10.2026. 25e
(same cities as test 1)

starting city: BEG
ending city: MAD
cities: FCO, ORY, BGY
beggining: 19.10.2026.
ending: 28.10.2026.
maximum number of stops: 3
minimum duration 5
maximum duration 12

output:
1: BEG BGY MAD = 80
2: BEG FCO ORY MAD = 43

must not appear:
0: BEG MAD = 40 (0 stops)
1: BEG BGY MAD = 35 (BGY MAD 29.10.2026. is outside the window)
1: BEG FCO MAD = 30 (4 nights < t_min)