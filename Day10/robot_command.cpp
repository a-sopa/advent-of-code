#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <vector>

using namespace std;

int find_shelter(const vector<string>& region) {
    vector<pair<int, int>> robots;
    vector<pair<int, int>> shelters;

    for (int y = 0; y < static_cast<int>(region.size()); y++) {
        for (int x = 0; x < static_cast<int>(region[y].size()); x++) {
            if (region[y][x] == '@') robots.push_back({y, x});
            if (region[y][x] == 'S') shelters.push_back({y, x});
        }
    }

    const int robot_count = static_cast<int>(robots.size());
    const int shelter_count = static_cast<int>(shelters.size());
    if (robot_count == 0 || robot_count != shelter_count) return -1;

    const int height = static_cast<int>(region.size());
    const int width = static_cast<int>(region[0].size());
    const int unreachable = numeric_limits<int>::max() / 4;
    vector<vector<int>> distances(robot_count, vector<int>(shelter_count, unreachable));
    const int dy[] = {-1, 1, 0, 0};
    const int dx[] = {0, 0, -1, 1};

    for (int robot = 0; robot < robot_count; robot++) {
        vector<vector<int>> distance(height, vector<int>(width, -1));
        queue<pair<int, int>> to_visit;
        auto [start_y, start_x] = robots[robot];
        distance[start_y][start_x] = 0;
        to_visit.push({start_y, start_x});

        while (!to_visit.empty()) {
            auto [y, x] = to_visit.front();
            to_visit.pop();

            for (int direction = 0; direction < 4; direction++) {
                int next_y = y + dy[direction];
                int next_x = x + dx[direction];

                if (next_y < 0 || next_y >= height || next_x < 0 || next_x >= width) continue;
                if (distance[next_y][next_x] != -1) continue;
                if (region[next_y][next_x] != '.' && region[next_y][next_x] != 'S' && region[next_y][next_x] != '@') continue;

                distance[next_y][next_x] = distance[y][x] + 1;
                to_visit.push({next_y, next_x});
            }
        }

        for (int shelter = 0; shelter < shelter_count; shelter++) {
            auto [shelter_y, shelter_x] = shelters[shelter];
            if (distance[shelter_y][shelter_x] >= 0) {
                distances[robot][shelter] = distance[shelter_y][shelter_x];
            }
        }
    }

    const int state_count = 1 << shelter_count;
    vector<vector<int>> memo(robot_count + 1, vector<int>(state_count, -1));
    auto assign_shelters = [&](auto&& self, int robot, int used_shelters) -> int {
        if (robot == robot_count) return 0;

        int& answer = memo[robot][used_shelters];
        if (answer != -1) return answer;
        answer = unreachable;

        for (int shelter = 0; shelter < shelter_count; shelter++) {
            if (used_shelters & (1 << shelter)) continue;
            if (distances[robot][shelter] == unreachable) continue;

            int remaining = self(self, robot + 1, used_shelters | (1 << shelter));
            if (remaining != unreachable) {
                answer = min(answer, distances[robot][shelter] + remaining);
            }
        }

        return answer;
    };

    int result = assign_shelters(assign_shelters, 0, 0);
    return result == unreachable ? -1 : result;
}

int main() {
    ifstream file("input.txt");
    if (!file) {
        cerr << "Erro ao abrir input.txt\n";
        return 1;
    }

    unsigned long long total_steps = 1;
    vector<string> region;
    string line;
    int region_count = 0;

    while (getline(file, line)) {
        if (line.empty()) {
            if (!region.empty()) {
                int steps = find_shelter(region);
                if (steps < 0) {
                    cerr << "Nao foi possivel atribuir um abrigo a cada robo.\n";
                    return 1;
                }
                cout << "Regiao " << ++region_count << ": " << steps << " instrucoes\n";
                total_steps *= static_cast<unsigned long long>(steps);
                region.clear();
            }
        } else {
            region.push_back(line);
        }
    }

    if (!region.empty()) {
        int steps = find_shelter(region);
        if (steps < 0) {
            cerr << "Nao foi possivel atribuir um abrigo a cada robo.\n";
            return 1;
        }
        cout << "Regiao " << ++region_count << ": " << steps << " instrucoes\n";
        total_steps *= static_cast<unsigned long long>(steps);
    }

    cout << "Produto: " << total_steps << '\n';
    return 0;
}
