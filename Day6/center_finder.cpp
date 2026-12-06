#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <sstream>
#include <unordered_set>
#include <queue>
#include <cmath>
#include <utility>

using namespace std;

void parse_line(const std::string& line, std::unordered_map<int, std::unordered_set<int>>& adjacents) {
    if (line.empty()) return;

    auto dash = line.find('-');
    int num1 = std::stoi(line.substr(0, dash));

    std::stringstream ss(line.substr(dash + 1));
    std::string token;
    while (std::getline(ss, token, ',')) {
        int n = std::stoi(token);
        adjacents[num1].insert(n);
        adjacents[n].insert(num1);
    }
}

int main(){
    std::ifstream file("input.txt");
    if (!file) {
        std::cerr << "Erro ao abrir input.txt\n";
        return 1;
    }

    std::string line;
    std::unordered_map<int, std::unordered_set<int>> adj;

    while (std::getline(file, line)){
        parse_line(line, adj);
    }


    std::queue<int> q;
    std::unordered_set<int> visited;
    
    for (const auto& [id, neighbors] : adj) {
        if (neighbors.size() < 4) {
            q.push(id);
            visited.insert(id);
        }
    }

    int center = -1;
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        center = curr;

        for (int next : adj[curr]) {
            if (visited.find(next) == visited.end()) {
                visited.insert(next);
                q.push(next);
            }
        }
    }


    std::cout << "Center: " << center << '\n';

    //---------PART TWO-------------
    /*
        ID 1: 47, 30
        ID 2: 29, 59
        ID 3: 56, 35
    */

    int N = static_cast<int>(std::round(std::sqrt(adj.size())));
    std::vector<std::vector<int>> grid(N, std::vector<int>(N));
    std::unordered_set<int> used;

    // 1. Choose the corner
    int corner = -1;
    for (const auto& [id, neighbors] : adj) {
        if (neighbors.size() == 2) {
            corner = id;
            break;
        }
    }

    grid[0][0] = corner;
    used.insert(corner);

    auto it = adj[corner].begin();
    grid[0][1] = *it++;
    grid[1][0] = *it;
    used.insert(grid[0][1]);
    used.insert(grid[1][0]);

    // 2. Fill the first line
    for (int c = 2; c < N; ++c) {
        for (int nxt : adj[grid[0][c - 1]]) {
            if (!used.count(nxt) && adj[nxt].size() < 4) {
                grid[0][c] = nxt;
                used.insert(nxt);
                break;
            }
        }
    }

    // 3. Fill the remaining lines
    for (int r = 1; r < N; ++r) {
        if (r >= 2) {
            for (int nxt : adj[grid[r - 1][0]]) {
                if (!used.count(nxt) && adj[nxt].size() < 4) {
                    grid[r][0] = nxt;
                    used.insert(nxt);
                    break;
                }
            }
        }

        for (int c = 1; c < N; ++c) {
            for (int nxt : adj[grid[r][c - 1]]) {
                if (!used.count(nxt) && adj[grid[r - 1][c]].count(nxt)) {
                    grid[r][c] = nxt;
                    used.insert(nxt);
                    break;
                }
            }
        }
    }

    // 4. Save the position (r, c) of each ID
    std::unordered_map<int, std::pair<int, int>> pos;
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            pos[grid[r][c]] = {r, c};
        }
    }

    auto transform = [N](int r, int c, int mode) -> std::pair<int, int> {
        if (mode >= 4) std::swap(r, c); // espelho
        switch (mode % 4) {
            case 0: return {r, c};
            case 1: return {c, N - 1 - r};
            case 2: return {N - 1 - r, N - 1 - c};
            default: return {N - 1 - c, r};
        }
    };

    // 5. Test 8 orientations to align IDs 1, 2, 3
    for (int mode = 0; mode < 8; ++mode) {
        auto [r1, c1] = transform(pos[1].first, pos[1].second, mode);
        int dx = 47 - r1;
        int dy = 30 - c1;

        auto [r2, c2] = transform(pos[2].first, pos[2].second, mode);
        auto [r3, c3] = transform(pos[3].first, pos[3].second, mode);

        if (r2 + dx == 29 && c2 + dy == 59 && r3 + dx == 56 && c3 + dy == 35) {
            auto [rt, ct] = transform(pos[2026].first, pos[2026].second, mode);
            std::cout << "2026: " << (rt + dx) << "," << (ct + dy) << '\n';
            break;
        }
    }
}