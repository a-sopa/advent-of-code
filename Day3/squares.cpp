#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ifstream file("input.txt");
    if (!file) {
        std::cerr << "Erro ao abrir input.txt\n";
        return 1;
    }

    std::vector<std::string> grid;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back(); // caso o ficheiro tenha CRLF no Windows
        }
        if (!line.empty()) {
            grid.push_back(std::move(line));
        }
    }

    int H = static_cast<int>(grid.size());
    int W = static_cast<int>(grid[0].size());
    long long squares = 0;

    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            if (grid[r][c] != '#') continue;

            int max_d = std::min(H - 1 - r, W - 1 - c);
            for (int d = 1; d <= max_d; ++d) {
                if (grid[r][c + d] == '#' &&
                    grid[r + d][c] == '#' &&
                    grid[r + d][c + d] == '#') {
                    squares++;
                }
            }
        }
    }

    std::cout << squares << '\n';
    return 0;
}