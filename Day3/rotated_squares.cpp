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

            for (int dr = 0; r + dr < H && dr <= c; ++dr) {
                for (int dc = 1; c + dc < W && r + dr + dc < H; ++dc) {
                    if (grid[r + dr][c + dc] == '#' &&
                        grid[r + dc][c - dr] == '#' &&
                        grid[r + dr + dc][c + dc - dr] == '#') {
                        squares++;
                    }
                }
            }
        }
    
    }

    std::cout << squares << '\n';
    return 0;
}