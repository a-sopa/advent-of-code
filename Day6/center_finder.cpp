#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <sstream>
#include <unordered_set>
#include <queue>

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


    std::cout << center << '\n';
}