#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

int main() {
    
    ifstream file ("/proc/meminfo");
    if (!file){
        cerr<<"FILE NOT FOUND";
        return 1;
    }
    long values_table[3];
        for (int i=0; i<3;i++){
           string line;
            getline(file,line);
            istringstream iss(line); //breaking apart the line into 3 parts
            string name, unit;
            long value;
            iss >> name >> value >> unit;
            value = value/1024; //KiB to MiB is /1024
            values_table[i] = value;
        }
        for (int i = 0; i<3; i++) {
            cout<<values_table[i]<<endl;
        }
        
return 0;
}
