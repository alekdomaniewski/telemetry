#include <chrono> //clocks
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <ctime>
#include <iomanip> //Input/Output manipulator
#include <sqlite3.h>
#include <csignal>

using namespace std;

// flag set by signal handler
// volatile = always re-read, sig_atomic_t = safe to change mid-interrupt
volatile sig_atomic_t running = 1;
sqlite3 *db;
long values_table[4];
string name_table[4];

bool readMemInfo(long valueTable[], string nameTable[])
{
  ifstream file("/proc/meminfo");
  if (!file)
  {
    cerr << "FILE NOT FOUND" << endl;
    return false;
  }
  for (int i = 0; i < 3; i++)
  {
    string line;
    getline(file, line);
    istringstream iss(line); // breaking apart the line into 3 parts
    string name, unit;
    long value;
    iss >> name >> value >> unit;
    value = value / 1024; // KiB to MiB is /1024
    valueTable[i] = value;
    nameTable[i] = name;
  }
  return true;
}

void calcMemUsed(long valueTable[], string nameTable[])
{
  long memUsed = valueTable[0] - valueTable[2];
  valueTable[3] = memUsed;
  nameTable[3] = "MemUsed:";
}

void printStats(long valueTable[], string nameTable[])
{
  for (int i = 0; i < 4; i++)
  {
    cout << nameTable[i] << " " << valueTable[i] << " MiB" << endl;
  }
}

void saveToCsv(long valueTable[])
{
  ofstream out("memory.csv", ios::app);
  time_t now = time(nullptr);
  out << put_time(localtime(&now), "%Y-%m-%d %H:%M:%S");
  for (int i = 0; i < 4; i++)
  {
    out << "," << valueTable[i];
  }
  out << endl;
}

void giveCsvTitle()
{
  ifstream file("memory.csv");
  string firstline;
  getline(file, firstline);
  if (firstline != "")
  {
    return;
  }
  else
  {
    ofstream out("memory.csv", ios::app);
    out << "timestamp,total_mib,free_mib,available_mib,used_mib" << endl;
  }
}

bool openDB()
{
  int rc = sqlite3_open("telemetry.db", &db);
  if (rc != SQLITE_OK)
  {
    cerr << "Can't open DB: " << sqlite3_errmsg(db) << endl;
    return false;
  }
  return true;
}

void saveToDb(long valueTable[])
{
  const char *sql =
      "INSERT INTO memory VALUES(";

  char *errMsg = nullptr;

  ostringstream buffer;
  time_t now = time(nullptr);
  buffer << sql << put_time(localtime(&now), "'%Y-%m-%d %H:%M:%S'");
  for (int i = 0; i < 4; i++)
  {
    buffer << "," << valueTable[i];
  }
  buffer << ")";
  string query = buffer.str();
  // return code = sql exec; .c_str() gives a string as
  // C-style text hands pointer to char inside query
  int rc = sqlite3_exec(db, query.c_str(), nullptr, nullptr, &errMsg);
  // cout << query <<endl; (debug)
  if (rc != SQLITE_OK)
  {
    cerr << "Insert failed: " << errMsg << endl;
    sqlite3_free(errMsg);
  }
}

void handleSigint(int sig)
{
  running = 0;
}

int main()
{
  giveCsvTitle();
  if (!openDB())
  {
    sqlite3_close(db);
    return 1;
  }
  signal(SIGINT, handleSigint);
  bool readFailed = false;
  while (running)
  {
    if (!readMemInfo(values_table, name_table))
    {
      readFailed = true;
      break;
    }
    calcMemUsed(values_table, name_table);
    saveToDb(values_table);
    printStats(values_table, name_table);
    saveToCsv(values_table);

    this_thread::sleep_for(chrono::seconds(1));
  }
  sqlite3_close(db);
  if (!readFailed)
  {
    cout << endl
         << "Process terminated successfully" << endl;
    return 0;
  }
  else
  {
    cerr << "COULD NOT READ DATA" << endl;
    return 1;
  }
}
