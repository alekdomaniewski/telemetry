# Telemetry

A Linux system telemetry tool written in C++.
It reads live system data from /proc (memory, later CPU)
and will save it for analysis.

## Build & run
g++ -Wall main.cpp -o meminfo
./meminfo

## Status
- [x] Read memory info from /proc/meminfo
- [x] Parse values into numbers
- [x] Collect data every second
- [x] Save readings to a CSV file
- [ ] Save readings to a database
- [ ] Analyze with Python + SQL

## Planned improvements
-[ ] Stop the collection loop cleanly ( after N readings or Ctrl+C via signal handler), so files are closed properly
- [ ] Make `readMemInfo` report whether reading succeeded, so stale values aren't printed or saved
- [ ] Move the value arrays from global scope into `main`