#include <sqlite3.h>
#include <iostream>
using namespace std;

sqlite3 *db;

void openDB()
{
    int rc = sqlite3_open("telemetry.db", &db);
    if (rc != SQLITE_OK)
    {
        cerr << "Can't open DB: " << sqlite3_errmsg(db) << endl;
        return;
    }
}
void insertRow()
{
    const char *sql =
        "INSERT INTO memory (timestamp, total, free, available, used) "
        "VALUES ('2026-12-16 17:50:00', 3380, 200, 1300, 2080);";

    char *errMsg = nullptr;
    int rc = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK)
    {
        cerr << "Insert failed: " << errMsg << endl;
        sqlite3_free(errMsg);
    }
}
int main() {
    openDB();
    insertRow();
    sqlite3_close(db);
    return 0;
}
