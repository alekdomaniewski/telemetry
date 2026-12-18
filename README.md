# Telemetry

A Linux system telemetry tool written in C++.
It reads live memory data from `/proc/meminfo` every second,
prints it to the terminal, and saves it to a CSV file and a SQLite database.

## Requirements
```
sudo apt install g++ sqlite3 libsqlite3-dev
```

## Build & run
Create the database and the `memory` table (first time only):
```
sqlite3 telemetry.db < schema.sql
```
Build and run (SQLite programs must be linked with `-lsqlite3`):
```
g++ -Wall main.cpp -lsqlite3 -o meminfo
./meminfo
```
Stop with `Ctrl+C`. Readings are saved to `memory.csv` and `telemetry.db`.

`db_test.cpp` is a small test program that inserts one fixed row:
```
g++ -Wall db_test.cpp -lsqlite3 -o db_test
```

## Query the data
```
sqlite3 telemetry.db "SELECT * FROM memory ORDER BY timestamp DESC LIMIT 10;"
```

## Status
- [x] Read memory info from /proc/meminfo
- [x] Parse values into numbers (MiB)
- [x] Collect data every second
- [x] Save readings to a CSV file
- [x] Create SQLite schema and test inserting a row from C++
- [x] Save readings to a database (SQLite)
- [ ] Analyze data with Python + SQL

## Planned improvements
- [ ] Stop the collection loop cleanly (after N readings or on Ctrl+C via a signal handler), so files and the database are closed properly
- [ ] Make `readMemInfo` report whether reading succeeded, so stale values aren't printed or saved
- [ ] Move the value arrays and the `db` pointer from global scope into `main`
- [ ] Use prepared statements (`sqlite3_prepare_v2` + bind) instead of building SQL strings
- [ ] Stop inserting if `openDB()` fails