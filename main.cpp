#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    
    ifstream file ("/proc/meminfo");
    if (!file){
        cerr<<"FILE NOT FOUND";
        return 1;
    }
        for (int i=0; i<3;i++){
           string line;
            getline(file,line);
            cout<<line<<endl;
        }
    
return 0;
}
