#include <fstream>
#include <iostream>
#include <cmath>

using namespace std;

char get_char(const std::string& seed, unsigned long long idx) {
    unsigned long long L0 = seed.size();
    while (idx >= L0) {
        unsigned long long offset = idx - L0;
        unsigned long long N = static_cast<unsigned long long>(
            (std::sqrt(1.0 + 8.0 * offset) - 1.0) / 2.0
        ) + 1;

        while (N * (N - 1) / 2 > offset) --N;
        while (N * (N + 1) / 2 <= offset) ++N;

        unsigned long long pos = offset - N * (N - 1) / 2;
        idx = (2 * N - 2) - pos;
    }
    return seed[idx];
}

int main(){
    std::string seed = "cnksbfmp";
    unsigned long long pass_start = 1315 + 100000000000000;
    int pass_len = 16;

    //Get password
    std::string password;

    for (int i = 0; i < pass_len; i++){
        password.push_back(get_char(seed, pass_start - 1 + i));
    }

    cout << "Password: " << password << endl;

    return 0;
}