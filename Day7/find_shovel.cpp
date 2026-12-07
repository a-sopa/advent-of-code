#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>

struct Rule {
    enum Type { FROM, BETWEEN } type;
    std::string a, b;
    long long dx = 0, dy = 0;
};

using Coord = std::pair<long long, long long>;

std::pair<long long, long long> parse_pair(const std::string& s) {
    auto comma = s.find(',');
    return {std::stoll(s.substr(0, comma)), std::stoll(s.substr(comma + 1))};
}

Coord solve(const std::string& name,
            const std::unordered_map<std::string, Rule>& rules,
            std::unordered_map<std::string, Coord>& coords) {
    if (auto it = coords.find(name); it != coords.end()) {
        return it->second;
    }

    const Rule& r = rules.at(name);
    Coord res;
    if (r.type == Rule::FROM) {
        auto [x, y] = solve(r.a, rules, coords);
        res = {x + r.dx, y + r.dy};
    } else {
        auto [x1, y1] = solve(r.a, rules, coords);
        auto [x2, y2] = solve(r.b, rules, coords);
        res = {(x1 + x2) / 2, (y1 + y2) / 2};
    }

    coords[name] = res;
    return res;
}

int main() {
    std::ifstream file("input.txt");
    if (!file) {
        std::cerr << "Erro ao abrir input.txt\n";
        return 1;
    }

    std::unordered_map<std::string, Rule> rules;
    std::unordered_map<std::string, Coord> coords;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string name, is_word, op;
        ss >> name >> is_word >> op;

        if (op == "at") {
            std::string xy;
            ss >> xy;
            coords[name] = parse_pair(xy);
        } else if (op == "between") {
            std::string a, and_word, b;
            ss >> a >> and_word >> b;
            rules[name] = {Rule::BETWEEN, a, b, 0, 0};
        } else {
            // op é "dx,dy"
            auto [dx, dy] = parse_pair(op);
            std::string from_word, src;
            ss >> from_word >> src;
            rules[name] = {Rule::FROM, src, "", dx, dy};
        }
    }

    auto [sx, sy] = solve("SHOVEL", rules, coords);
    std::cout << sx << "," << sy << '\n';
    return 0;
}