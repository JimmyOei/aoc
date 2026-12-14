#include <algorithm>
#include <bit>
#include <climits>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stack>
#include <stdexcept>
#include <string>
#include <vector>

constexpr const char* kInputFile = "input.txt";

struct Pos {
  int row;
  int col;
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

std::vector<std::vector<char>> GetGrid(const std::vector<std::string>& lines) {
  const auto m = lines.size();
  const auto n = lines[0].size();
  std::vector<std::vector<char>> grid(m, std::vector<char>(n));
  for (std::size_t i = 0; i < m; i++) {
    for (std::size_t j = 0; j < n; j++) {
      grid[i][j] = lines[i][j];
    }
  }

  return grid;
}

constexpr int64_t GetBaseCost(char c) {
  switch (c) {
    case '|':
      return 2;
    case '-':
      return 3;
    case 'F':
      return 5;
    case '7':
      return 7;
    case 'L':
      return 11;
    case 'J':
      return 13;
  }
  throw std::runtime_error("Character has no base cost");
}

int64_t GetPrintCost(const std::vector<std::vector<char>> grid) {
  const auto m = grid.size();
  const auto n = grid[0].size();
  int64_t cost = 0;
  for (std::size_t i = 0; i < m; i++) {
    for (std::size_t j = 0; j < n; j++) {
      if (grid[i][j] == '#' || grid[i][j] == '.') {
        continue;
      }

      cost += GetBaseCost(grid[i][j]) * (1 + i + (j * 1000));
    }
  }

  return cost;
}

enum Dir : uint8_t { N = 1, E = 2, S = 4, W = 8 };

constexpr uint8_t Mask(char c) {
  switch (c) {
    case '|':
      return N | S;
    case '-':
      return E | W;
    case 'F':
      return E | S;
    case '7':
      return W | S;
    case 'L':
      return N | E;
    case 'J':
      return N | W;
  }
  return 0;
}

constexpr char FromMask(uint8_t m) {
  for (char c : {'|', '-', 'F', '7', 'L', 'J'}) {
    if (Mask(c) == m) {
      return c;
    }
  }
  return '.';
}

constexpr uint8_t Opposite(uint8_t d) {
  switch (d) {
    case N:
      return S;
    case S:
      return N;
    case E:
      return W;
    case W:
      return E;
  }
  return 0;
}

struct Step {
  int dr, dc;
  uint8_t dir;
};
constexpr Step kSteps[] = {{-1, 0, N}, {0, 1, E}, {1, 0, S}, {0, -1, W}};

int64_t Part1(std::vector<std::vector<char>> grid) {
  const int m = static_cast<int>(grid.size());
  const int n = static_cast<int>(grid[0].size());

  auto in_bounds = [&](int r, int c) {
    return r >= 0 && r < m && c >= 0 && c < n;
  };

  std::stack<Pos> check_tiles;

  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      check_tiles.push({i, j});
    }
  }

  while (!check_tiles.empty()) {
    const auto [i, j] = check_tiles.top();
    check_tiles.pop();
    if (grid[i][j] != '.') {
      continue;
    }

    uint8_t must = 0;
    uint8_t may = 0;
    for (const auto& [dr, dc, dir] : kSteps) {
      const int r = i + dr, c = j + dc;
      if (!in_bounds(r, c)) {
        continue;
      }

      const char nc = grid[r][c];
      if (Mask(nc) & Opposite(dir)) {
        must |= dir;
        may |= dir;
      } else if (nc == '.') {
        may |= dir;
      }
    }
    const uint8_t open = std::popcount(must) == 2  ? must
                         : std::popcount(may) == 2 ? may
                                                   : 0;
    grid[i][j] = FromMask(open);
    if (grid[i][j] != '.') {
      for (const auto& [dr, dc, dir] : kSteps) {
        if (may & dir) {
          check_tiles.push({i + dr, j + dc});
        }
      }
    }
  }
  return GetPrintCost(grid);
}

struct UnionFind {
  std::vector<int> parent;
  std::vector<int> size;

  explicit UnionFind(int count) : parent(count), size(count, 1) {
    std::iota(parent.begin(), parent.end(), 0);
  }

  int Find(int x) {
    while (parent[x] != x) {
      x = parent[x];
    }
    return x;
  }

  void Union(int a, int b) {
    a = Find(a);
    b = Find(b);
    if (a == b) {
      return;
    }
    parent[b] = a;
    size[a] += size[b];
  }
};

bool Propagate(std::vector<std::vector<char>>& grid) {
  const int m = static_cast<int>(grid.size());
  const int n = static_cast<int>(grid[0].size());

  auto in_bounds = [&](int r, int c) {
    return r >= 0 && r < m && c >= 0 && c < n;
  };

  int total = 0;
  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      if (grid[i][j] != '#') {
        total++;
      }
    }
  }

  UnionFind uf(m * n);
  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      for (const auto& [dr, dc, dir] : kSteps) {
        if (!(Mask(grid[i][j]) & dir)) {
          continue;
        }

        const int r = i + dr, c = j + dc;
        if (!in_bounds(r, c) || grid[r][c] == '#') {
          return false;
        }
        const bool points_back = Mask(grid[r][c]) & Opposite(dir);
        if (grid[r][c] != '.' && !points_back) {
          return false;
        }
        if (points_back && (dir == N || dir == W)) {
          continue;
        }

        const int root = uf.Find(i * n + j);
        if (root == uf.Find(r * n + c) && uf.size[root] < total) {
          return false;
        }
        uf.Union(i * n + j, r * n + c);
      }
    }
  }

  auto closes_small_loop = [&](int i, int j, int r, int c) {
    const int root = uf.Find(i * n + j);
    return root == uf.Find(r * n + c) && uf.size[root] < total;
  };

  std::stack<Pos> check_tiles;
  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      check_tiles.push({i, j});
    }
  }

  while (!check_tiles.empty()) {
    const auto [i, j] = check_tiles.top();
    check_tiles.pop();
    if (grid[i][j] != '.') {
      continue;
    }

    uint8_t must = 0;
    uint8_t may = 0;
    for (const auto& [dr, dc, dir] : kSteps) {
      const int r = i + dr, c = j + dc;
      if (!in_bounds(r, c)) {
        continue;
      }

      const char nc = grid[r][c];
      if (Mask(nc) & Opposite(dir)) {
        must |= dir;
        may |= dir;
      } else if (nc == '.' && !closes_small_loop(i, j, r, c)) {
        may |= dir;
      }
    }

    if (std::popcount(must) > 2 || std::popcount(may) < 2) {
      return false;
    }

    const uint8_t open = std::popcount(must) == 2  ? must
                         : std::popcount(may) == 2 ? may
                                                   : 0;
    if (open == 0) {
      continue;
    }

    grid[i][j] = FromMask(open);
    for (const auto& [dr, dc, dir] : kSteps) {
      if (open & dir) {
        uf.Union(i * n + j, (i + dr) * n + (j + dc));
      }
      if (may & dir) {
        check_tiles.push({i + dr, j + dc});
      }
    }
  }

  return true;
}

bool Solve(std::vector<std::vector<char>>& grid) {
  if (!Propagate(grid)) {
    return false;
  }

  const int m = static_cast<int>(grid.size());
  const int n = static_cast<int>(grid[0].size());

  std::vector<char> best_options;
  Pos best_tile = {-1, -1};
  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      if (grid[i][j] != '.') {
        continue;
      }

      std::vector<char> options;
      for (char pipe : {'|', '-', 'F', '7', 'L', 'J'}) {
        bool fits = true;
        for (const auto& [dr, dc, dir] : kSteps) {
          const int r = i + dr, c = j + dc;
          const bool inside = r >= 0 && r < m && c >= 0 && c < n;
          const bool points_at_me =
              inside && (Mask(grid[r][c]) & Opposite(dir));
          const bool can_connect =
              inside && (points_at_me || grid[r][c] == '.');
          if (Mask(pipe) & dir ? !can_connect : points_at_me) {
            fits = false;
          }
        }
        if (fits) {
          options.push_back(pipe);
        }
      }

      if (best_tile.row == -1 || options.size() < best_options.size()) {
        best_options = options;
        best_tile = {i, j};
      }
    }
  }

  if (best_tile.row == -1) {
    return true;  // no '.' left: solved
  }

  for (char pipe : best_options) {
    auto attempt = grid;
    attempt[best_tile.row][best_tile.col] = pipe;
    if (Solve(attempt)) {
      grid = attempt;
      return true;
    }
  }
  return false;
}

int64_t Part2(std::vector<std::vector<char>> grid) {
  if (!Solve(grid)) {
    throw std::runtime_error("No single loop possible");
  }
  return GetPrintCost(grid);
}

int main() {
  try {
    const auto lines = ReadLines(kInputFile);
    const auto grid = GetGrid(lines);
    const auto part1 = Part1(grid);
    std::cout << "Part 1: " << part1 << '\n';
    const auto part2 = Part2(grid);
    std::cout << "Part 2: " << part2 << '\n';
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }

  return 0;
}