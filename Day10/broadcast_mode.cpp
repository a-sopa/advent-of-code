#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct StateHash {
    size_t operator()(const vector<int>& state) const {
        size_t seed = 0;
        for (int position : state) {
            seed ^= std::hash<int>{}(position) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        }
        return seed;
    }
};

struct SearchNode {
    vector<int> positions;
    int steps;
    int estimate;
};

struct CompareNodes {
    bool operator()(const SearchNode& left, const SearchNode& right) const {
        return left.estimate > right.estimate;
    }
};

int find_minimum_instructions(const vector<string>& region) {
    vector<pair<int, int>> robots;
    vector<pair<int, int>> shelters;

    for (int y = 0; y < static_cast<int>(region.size()); y++) {
        for (int x = 0; x < static_cast<int>(region[y].size()); x++) {
            if (region[y][x] == '@') robots.push_back({y, x});
            if (region[y][x] == 'S') shelters.push_back({y, x});
        }
    }

    if (robots.empty() || robots.size() != shelters.size()) return -1;

    const int height = static_cast<int>(region.size());
    const int width = static_cast<int>(region[0].size());
    vector<vector<int>> cell_id(height, vector<int>(width, -1));
    vector<pair<int, int>> cells;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (region[y][x] == '.' || region[y][x] == '@' || region[y][x] == 'S') {
                cell_id[y][x] = static_cast<int>(cells.size());
                cells.push_back({y, x});
            }
        }
    }

    const int cell_count = static_cast<int>(cells.size());
    const int dy[] = {-1, 1, 0, 0};
    const int dx[] = {0, 0, -1, 1};
    vector<array<int, 4>> next_cell(cell_count);

    for (int id = 0; id < cell_count; id++) {
        auto [y, x] = cells[id];
        for (int direction = 0; direction < 4; direction++) {
            int next_y = y + dy[direction];
            int next_x = x + dx[direction];
            next_cell[id][direction] = -1;
            if (next_y >= 0 && next_y < height && next_x >= 0 && next_x < width) {
                next_cell[id][direction] = cell_id[next_y][next_x];
            }
        }
    }

    vector<int> shelter_ids;
    vector<bool> is_shelter(cell_count, false);
    for (auto [y, x] : shelters) {
        int id = cell_id[y][x];
        shelter_ids.push_back(id);
        is_shelter[id] = true;
    }

    // Distance from every open cell to its nearest shelter, used as an A* lower bound.
    vector<int> distance_to_shelter(cell_count, -1);
    queue<int> to_visit;
    for (int id : shelter_ids) {
        distance_to_shelter[id] = 0;
        to_visit.push(id);
    }

    while (!to_visit.empty()) {
        int current = to_visit.front();
        to_visit.pop();
        for (int neighbor : next_cell[current]) {
            if (neighbor >= 0 && distance_to_shelter[neighbor] == -1) {
                distance_to_shelter[neighbor] = distance_to_shelter[current] + 1;
                to_visit.push(neighbor);
            }
        }
    }

    auto heuristic = [&](const vector<int>& positions) {
        int lower_bound = 0;
        for (int position : positions) {
            if (distance_to_shelter[position] == -1) return numeric_limits<int>::max() / 4;
            lower_bound = max(lower_bound, distance_to_shelter[position]);
        }
        return lower_bound;
    };

    vector<int> start;
    for (auto [y, x] : robots) start.push_back(cell_id[y][x]);
    sort(start.begin(), start.end());

    priority_queue<SearchNode, vector<SearchNode>, CompareNodes> frontier;
    unordered_map<vector<int>, int, StateHash> best_steps;
    best_steps[start] = 0;
    frontier.push({start, 0, heuristic(start)});

    while (!frontier.empty()) {
        SearchNode current = frontier.top();
        frontier.pop();

        auto known = best_steps.find(current.positions);
        if (known == best_steps.end() || known->second != current.steps) continue;

        bool all_in_shelters = true;
        for (int position : current.positions) {
            if (!is_shelter[position]) {
                all_in_shelters = false;
                break;
            }
        }
        if (all_in_shelters) return current.steps;

        for (int direction = 0; direction < 4; direction++) {
            vector<int> next_positions;
            next_positions.reserve(current.positions.size());

            for (int position : current.positions) {
                int destination = next_cell[position][direction];
                next_positions.push_back(destination == -1 ? position : destination);
            }

            // Robots may not occupy the same path or shelter after an instruction.
            sort(next_positions.begin(), next_positions.end());
            bool collision = false;
            for (int i = 1; i < static_cast<int>(next_positions.size()); i++) {
                if (next_positions[i] == next_positions[i - 1]) {
                    collision = true;
                    break;
                }
            }
            if (collision) continue;

            int next_steps = current.steps + 1;
            auto previous = best_steps.find(next_positions);
            if (previous != best_steps.end() && previous->second <= next_steps) continue;

            best_steps[next_positions] = next_steps;
            frontier.push({next_positions, next_steps, next_steps + heuristic(next_positions)});
        }
    }

    return -1;
}

int main() {
    ifstream file("input.txt");
    if (!file) {
        cerr << "Erro ao abrir input.txt\n";
        return 1;
    }

    unsigned long long product = 1;
    int region_number = 0;
    vector<string> region;
    string line;

    auto process_region = [&]() {
        if (region.empty()) return true;

        int instructions = find_minimum_instructions(region);
        if (instructions < 0) {
            cerr << "Nao foi possivel colocar todos os robos em abrigos.\n";
            return false;
        }

        cout << "Regiao " << ++region_number << ": " << instructions << " instrucoes\n";
        product *= static_cast<unsigned long long>(instructions);
        region.clear();
        return true;
    };

    while (getline(file, line)) {
        if (line.empty()) {
            if (!process_region()) return 1;
        } else {
            region.push_back(line);
        }
    }

    if (!process_region()) return 1;

    cout << "Produto: " << product << '\n';
    return 0;
}
