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

## Database setup
Create the SQLite database and the `memory` table (run once):
```
sqlite3 telemetry.db < schema.sql
```
Programs that use SQLite must be linked with `-lsqlite3`:
```
g++ -Wall db_test.cpp -o db_test -lsqlite3
```

## Status
- [x] Read memory info from /proc/meminfo
- [x] Parse values into numbers (MiB)
- [x] Collect data every second
- [x] Save readings to a CSV file
- [x] Create SQLite schema and test inserting a row from C++
- [ ] Save readings to a database (SQLite)
- [ ] Analyze data with Python + SQL

## Planned improvements
- [ ] Stop the collection loop cleanly (after N readings or on Ctrl+C via a signal handler), so files are closed properly
- [ ] Make `readMemInfo` report whether reading succeeded, so stale values aren't printed or saved
- [ ] Move the value arrays from global scope into `main`
- [ ] Use prepared statements (`sqlite3_prepare_v2` + bind) instead of building SQL strings
- [ ] Stop inserting if `openDB()` fails