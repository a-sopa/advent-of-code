#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

struct Statement {
    enum Type { AT, FROM, BETWEEN } type;
    std::string name, a, b;
    long long x = 0, y = 0;
};

std::pair<long long, long long> parse_pair(const std::string& s) {
    auto comma = s.find(',');
    return {std::stoll(s.substr(0, comma)), std::stoll(s.substr(comma + 1))};
}

int main() {
    std::ifstream file("input.txt");
    if (!file) {
        std::cerr << "Erro ao abrir input.txt\n";
        return 1;
    }

    std::vector<Statement> statements;
    std::vector<std::string> names;
    std::unordered_map<std::string, std::size_t> indices;
    auto add_name = [&](const std::string& name) {
        if (indices.find(name) == indices.end()) {
            indices[name] = names.size();
            names.push_back(name);
        }
    };

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string name, is_word, op;
        ss >> name >> is_word >> op;
        add_name(name);

        if (op == "at") {
            std::string xy;
            ss >> xy;
            auto [x, y] = parse_pair(xy);
            statements.push_back({Statement::AT, name, "", "", x, y});
        } else if (op == "between") {
            std::string a, and_word, b;
            ss >> a >> and_word >> b;
            add_name(a);
            add_name(b);
            statements.push_back({Statement::BETWEEN, name, a, b});
        } else {
            auto [dx, dy] = parse_pair(op);
            std::string from_word, src;
            ss >> from_word >> src;
            add_name(src);
            statements.push_back({Statement::FROM, name, src, "", dx, dy});
        }
    }

    const std::size_t variable_count = names.size();
    const std::size_t rhs_x = variable_count;
    const std::size_t rhs_y = variable_count + 1;
    std::vector<std::vector<long double>> matrix(
        statements.size(), std::vector<long double>(variable_count + 2, 0));

    for (std::size_t row = 0; row < statements.size(); ++row) {
        const Statement& s = statements[row];
        const std::size_t name = indices.at(s.name);

        if (s.type == Statement::AT) {
            matrix[row][name] += 1;
            matrix[row][rhs_x] = s.x;
            matrix[row][rhs_y] = s.y;
        } else if (s.type == Statement::FROM) {
            matrix[row][name] += 1;
            matrix[row][indices.at(s.a)] -= 1;
            matrix[row][rhs_x] = s.x;
            matrix[row][rhs_y] = s.y;
        } else {
            matrix[row][name] += 2;
            matrix[row][indices.at(s.a)] -= 1;
            matrix[row][indices.at(s.b)] -= 1;
        }
    }

    const long double epsilon = 1e-8L;
    std::vector<std::size_t> pivot_columns;
    std::vector<std::size_t> pivot_rows(variable_count, statements.size());
    std::size_t rank = 0;

    for (std::size_t col = 0; col < variable_count && rank < statements.size(); ++col) {
        std::size_t pivot = rank;
        for (std::size_t row = rank + 1; row < statements.size(); ++row) {
            if (std::fabs(matrix[row][col]) > std::fabs(matrix[pivot][col])) {
                pivot = row;
            }
        }
        if (std::fabs(matrix[pivot][col]) <= epsilon) continue;

        std::swap(matrix[rank], matrix[pivot]);
        const long double divisor = matrix[rank][col];
        for (std::size_t j = 0; j < variable_count + 2; ++j) {
            matrix[rank][j] /= divisor;
        }

        for (std::size_t row = 0; row < statements.size(); ++row) {
            if (row == rank) continue;
            const long double factor = matrix[row][col];
            if (std::fabs(factor) <= epsilon) continue;
            for (std::size_t j = 0; j < variable_count + 2; ++j) {
                matrix[row][j] -= factor * matrix[rank][j];
            }
        }

        pivot_columns.push_back(col);
        pivot_rows[col] = rank;
        ++rank;
    }

    for (std::size_t row = rank; row < statements.size(); ++row) {
        bool zero_row = true;
        for (std::size_t col = 0; col < variable_count; ++col) {
            if (std::fabs(matrix[row][col]) > epsilon) {
                zero_row = false;
                break;
            }
        }
        if (zero_row && (std::fabs(matrix[row][rhs_x]) > epsilon ||
                         std::fabs(matrix[row][rhs_y]) > epsilon)) {
            std::cerr << "Inconsistent coordinate instructions\n";
            return 1;
        }
    }

    const std::size_t x_index = indices.at("X");
    const std::size_t x_row = pivot_rows[x_index];
    if (x_row == statements.size()) {
        std::cerr << "The coordinate of X is not uniquely determined\n";
        return 1;
    }

    for (std::size_t col = 0; col < variable_count; ++col) {
        if (pivot_rows[col] == statements.size() &&
            std::fabs(matrix[x_row][col]) > epsilon) {
            std::cerr << "The coordinate of X is not uniquely determined\n";
            return 1;
        }
    }

    const long double x = matrix[x_row][rhs_x];
    const long double y = matrix[x_row][rhs_y];
    const long long rounded_x = std::llround(x);
    const long long rounded_y = std::llround(y);
    if (std::fabs(x - rounded_x) > epsilon || std::fabs(y - rounded_y) > epsilon) {
        std::cerr << "The coordinate of X is not an integer\n";
        return 1;
    }

    std::cout << rounded_x << ',' << rounded_y << '\n';
    return 0;
}
