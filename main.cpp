#include <chrono> //clocks
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <ctime>
#include <iomanip> //Input/Output manipulator

using namespace std;

long values_table[4];
string name_table[4];

void readMemInfo(long valueTable[], string nameTable[])
{
  ifstream file("/proc/meminfo");
  if (!file)
  {
    cerr << "FILE NOT FOUND" << endl;
    return;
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
int main()
{
  giveCsvTitle();
  while (true)
  {

    readMemInfo(values_table, name_table);
    calcMemUsed(values_table, name_table);
    printStats(values_table, name_table);
    saveToCsv(values_table);

    this_thread::sleep_for(chrono::seconds(1));
  }

  return 0;
}
