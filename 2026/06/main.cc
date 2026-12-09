#include <algorithm>
#include <charconv>
#include <climits>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <queue>
#include <set>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

constexpr const char* kInputFile = "input.txt";

struct Point {
  int row;
  int col;
};

Point Transform(const Point& p, bool swap, int sign_x, int sign_y) {
  int first = swap ? p.col : p.row;
  int second = swap ? p.row : p.col;
  return {.row = sign_x * first, .col = sign_y * second};
}

std::vector<std::string> ReadLines(const std::string& path) {
  std::ifstream file(path);
  if (!file.is_open()) {
    throw std::runtime_error("File open failed " + path);
  }

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(file, line)) {
    lines.push_back(line);
  }

  return lines;
}

std::unordered_map<int, std::set<int>> GetAdjGraph(
    const std::vector<std::string>& lines) {
  std::unordered_map<int, std::set<int>> adj;

  for (const auto& line : lines) {
    std::size_t n = line.size();
    std::size_t i = 0;

    int id = 0;
    auto r = std::from_chars(line.data() + i, line.data() + n, id);
    i = r.ptr - line.data() + 1;

    while (i < n) {
      int value = 0;
      r = std::from_chars(line.data() + i, line.data() + n, value);
      adj[id].insert(value);
      adj[value].insert(id);
      i = r.ptr - line.data() + 1;
    }
  }

  return adj;
}

std::unordered_map<int, int> Bfs(
    const std::unordered_map<int, std::set<int>>& adj, const int node) {
  std::queue<int> q;
  q.push(node);

  std::unordered_map<int, int> steps;
  int step = 0;
  while (q.size() > 0) {
    auto n = q.size();
    while (n > 0) {
      n--;
      auto i = q.front();
      q.pop();
      if (steps.contains(i)) {
        continue;
      }
      steps[i] = step;
      for (auto neighbour : adj.at(i)) {
        if (!steps.contains(neighbour)) {
          q.push(neighbour);
        }
      }
    }
    step++;
  }

  return steps;
}

std::int64_t Part1(const std::vector<std::string>& lines) {
  std::int64_t res = 0;
  auto adj = GetAdjGraph(lines);

  std::vector<int> corners;
  for (const auto& [node, neighbours] : adj) {
    if (neighbours.size() == 2) {
      corners.push_back(node);
    }
  }

  std::unordered_map<int, int> lowest_steps;
  for (const auto& i : corners) {
    std::unordered_map<int, int> steps = Bfs(adj, i);
    for (const auto& [node, step] : steps) {
      if (lowest_steps.contains(node)) {
        lowest_steps[node] = std::min(lowest_steps[node], step);
      } else {
        lowest_steps[node] = step;
      }
    }
  }

  int largest = 0;
  for (const auto& [node, step] : lowest_steps) {
    if (step > largest) {
      res = node;
      largest = step;
    }
  }

  return res;
}

std::string Part2(const std::vector<std::string>& lines) {
  auto adj = GetAdjGraph(lines);

  std::vector<int> corners;
  for (const auto& [node, neighbours] : adj) {
    if (neighbours.size() == 2) {
      corners.push_back(node);
    }
  }

  int a = corners[0];
  std::unordered_map<int, int> dist_a = Bfs(adj, a);
  int b = dist_a[corners[1]] < dist_a[corners[2]] ? corners[1] : corners[2];
  int n = dist_a[b];
  std::unordered_map<int, int> dist_b = Bfs(adj, b);

  std::unordered_map<int, Point> points;
  for (const auto& [node, d_a] : dist_a) {
    points[node] = {
        .row = (d_a + dist_b.at(node) - n) / 2,
        .col = (d_a - dist_b.at(node) + n) / 2,
    };
  }

  const std::unordered_map<int, Point> targets = {
      {1, {.row = 47, .col = 30}},
      {2, {.row = 29, .col = 59}},
      {3, {.row = 56, .col = 35}},
  };
  constexpr int kTargetLight = 2026;

  for (bool swap : {false, true}) {
    for (int sign_x : {1, -1}) {
      for (int sign_y : {1, -1}) {
        Point t1 = Transform(points.at(1), swap, sign_x, sign_y);
        int dx = targets.at(1).row - t1.row;
        int dy = targets.at(1).col - t1.col;

        bool all_match = true;
        for (const auto& [light, target] : targets) {
          Point t = Transform(points.at(light), swap, sign_x, sign_y);
          if (t.row + dx != target.row || t.col + dy != target.col) {
            all_match = false;
          }
        }

        if (all_match) {
          Point t = Transform(points.at(kTargetLight), swap, sign_x, sign_y);
          return std::to_string(t.row + dx) + "," + std::to_string(t.col + dy);
        }
      }
    }
  }

  throw std::runtime_error("no orientation matches lights 1, 2 and 3");
}

int main() {
  try {
    const auto lines = ReadLines(kInputFile);
    std::cout << "Part 1: " << Part1(lines) << '\n';
    std::cout << "Part 2: " << Part2(lines) << '\n';
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }

  return 0;
}