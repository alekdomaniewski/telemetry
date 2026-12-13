# Telemetry

A Linux system telemetry tool written in C++.
It reads live system data from /proc (memory, later CPU)
and will save it for analysis.

## Build & run
g++ -Wall main.cpp -o meminfo
./meminfo

## Status
- [x] Read memory info from /proc/meminfo
- [ ] Parse values into numbers
- [ ] Collect data every second
- [ ] Save to file / database
- [ ] Analyze with Python + SQL