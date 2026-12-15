#include <algorithm>
#include <array>
#include <bit>
#include <climits>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <stack>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

constexpr const char* kInputFile = "input.txt";

struct Region {
  std::vector<std::string> grid;
  const int m;
  const int n;
  bool InBoundary(int i, int j) { return i >= 0 && i < m && j >= 0 && j < n; }
};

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

std::vector<Region> GetRegions(const std::vector<std::string>& lines) {
  std::vector<Region> regions;
  std::vector<std::string> current;

  for (const auto& line : lines) {
    if (line.empty()) {
      const int rows = static_cast<int>(current.size());
      const int cols = static_cast<int>(current[0].size());
      regions.push_back(Region{std::move(current), rows, cols});
      current.clear();
      continue;
    }
    current.push_back(line);
  }

  if (!current.empty()) {
    const int rows = static_cast<int>(current.size());
    const int cols = static_cast<int>(current[0].size());
    regions.push_back(Region{std::move(current), rows, cols});
  }

  return regions;
}

constexpr std::array<std::pair<int, int>, 4> kDirs = {
    {{0, 1}, {0, -1}, {1, 0}, {-1, 0}}};

int Bfs(std::vector<std::string> g, int sr, int sc) {
  std::queue<std::pair<int, int>> q;
  q.push({sr, sc});
  int steps = 0;
  while (!q.empty()) {
    int n = q.size();
    while (n > 0) {
      auto [r, c] = q.front();
      if (g[r][c] == 'S') {
        return steps;
      }
      q.pop();
      g[r][c] = '#';
      for (const auto& [dr, dc] : kDirs) {
        int nr = r + dr, nc = c + dc;
        if (g[nr][nc] == '#') {
          continue;
        }
        q.push({nr, nc});
      }
      n--;
    }
    steps++;
  }

  return -1;
}

int MinCostToShelter(const Region& region) {
  int cost = 0;
  for (auto i = 0; i < region.m; i++) {
    for (auto j = 0; j < region.n; j++) {
      if (region.grid.at(i).at(j) == '@') {
        int c = Bfs(region.grid, i, j);
        // std::cout << c << '\n';
        cost += c;
      }
    }
  }

  return cost;
}

int64_t Part1(std::vector<Region> regions) {
  int64_t total_cost = 1;
  for (const auto& region : regions) {
    int64_t c = MinCostToShelter(region);
    // std::cout << "region: " << c << '\n';
    total_cost *= c;
  }
  return total_cost;
}

std::vector<std::vector<int>> DistToShelter(const std::vector<std::string>& g) {
  const int m = g.size();
  const int n = g[0].size();
  std::vector<std::vector<int>> dist(m, std::vector<int>(n, -1));
  std::queue<std::pair<int, int>> q;
  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      if (g[i][j] == 'S') {
        dist[i][j] = 0;
        q.push({i, j});
      }
    }
  }

  while (!q.empty()) {
    auto [r, c] = q.front();
    q.pop();
    for (const auto& [dr, dc] : kDirs) {
      int nr = r + dr, nc = c + dc;
      if (g[nr][nc] == '#' || dist[nr][nc] != -1) {
        continue;
      }
      dist[nr][nc] = dist[r][c] + 1;
      q.push({nr, nc});
    }
  }

  return dist;
}

int MinCostToShelter2(const std::vector<std::string>& g) {
  using State = std::vector<std::pair<int, int>>;

  const auto dist = DistToShelter(g);

  State start;
  for (int i = 0; i < static_cast<int>(g.size()); i++) {
    for (int j = 0; j < static_cast<int>(g[i].size()); j++) {
      if (g[i][j] == '@') {
        start.push_back({i, j});
      }
    }
  }

  auto heuristic = [&dist](const State& s) {
    int worst = 0;
    for (const auto& [r, c] : s) {
      worst = std::max(worst, dist[r][c]);
    }
    return worst;
  };

  auto all_sheltered = [&g](const State& s) {
    return std::all_of(s.begin(), s.end(), [&g](const auto& p) {
      return g[p.first][p.second] == 'S';
    });
  };

  using Item = std::pair<int, State>;
  std::priority_queue<Item, std::vector<Item>, std::greater<>> pq;
  std::map<State, int> best;

  best[start] = 0;
  pq.push({heuristic(start), start});

  while (!pq.empty()) {
    auto [f, s] = pq.top();
    pq.pop();

    const int steps = best[s];
    if (f > steps + heuristic(s)) {
      continue;
    }
    if (all_sheltered(s)) {
      return steps;
    }

    for (const auto& [dr, dc] : kDirs) {
      State next = s;
      for (auto& [r, c] : next) {
        if (g[r + dr][c + dc] != '#') {
          r += dr;
          c += dc;
        }
      }

      auto it = best.find(next);
      if (it == best.end() || steps + 1 < it->second) {
        best[next] = steps + 1;
        const int priority = steps + 1 + heuristic(next);
        pq.push({priority, std::move(next)});
      }
    }
  }

  return -1;
}

int64_t Part2(const std::vector<Region>& regions) {
  int64_t total_cost = 1;
  for (const auto& region : regions) {
    int64_t c = MinCostToShelter2(region.grid);
    // std::cout << "region: " << c << '\n';
    total_cost *= c;
  }
  return total_cost;
}

int main() {
  try {
    const auto lines = ReadLines(kInputFile);
    const auto regions = GetRegions(lines);
    const auto part1 = Part1(regions);
    std::cout << "Part 1: " << part1 << '\n';
    const auto part2 = Part2(regions);
    std::cout << "Part 2: " << part2 << '\n';
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }

  return 0;
}