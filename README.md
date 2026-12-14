# Telemetry

A Linux system telemetry tool written in C++.
It reads live memory data from `/proc/meminfo` every second,
prints it to the terminal, and saves it to a CSV file for analysis.

## Build & run
```
g++ -Wall main.cpp -o meminfo
./meminfo
```
Stop with `Ctrl+C`. Readings are saved to `memory.csv`.

## Status
- [x] Read memory info from /proc/meminfo
- [x] Parse values into numbers (MiB)
- [x] Collect data every second
- [x] Save readings to a CSV file
- [ ] Save readings to a database (SQLite)
- [ ] Analyze data with Python + SQL

## Planned improvements
- [ ] Stop the collection loop cleanly (after N readings or on Ctrl+C via a signal handler), so files are closed properly
- [ ] Make `readMemInfo` report whether reading succeeded, so stale values aren't printed or saved
- [ ] Move the value arrays from global scope into `main`