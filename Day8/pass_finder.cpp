#include <fstream>
#include <iostream>

using namespace std;

int main(){
    std::string seed = "cnksbfmp";
    int pass_start = 1315;
    int pass_len = 16;
    int head = 0;

    for (int counter = 0; seed.size() < pass_start + pass_len; counter++){       
        for (int j = head+counter; j >= head ; --j){
            seed.push_back(seed[j]);
        }

        head++;
    }

    //Get password
    std::string password;

    for (int i = 0; i < pass_len; i++){
        password.push_back(seed[pass_start - 1 + i]);
    }

    cout << "Password: " << password << endl;

    return 0;
}