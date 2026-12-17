#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

constexpr const char* kInputFile = "input.txt";

using Grid = std::vector<std::string>;

enum class Dir { N, E, S, W };

constexpr std::array<Dir, 4> kDirs = {Dir::N, Dir::E, Dir::S, Dir::W};

struct Pos {
  int y, x;
};

constexpr std::array<Pos, 4> kDelta = {{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}};

constexpr std::int64_t kInf = std::numeric_limits<std::int64_t>::max() / 4;

constexpr int kExpansions = 8;
constexpr char kStartRoom = 'T';

using DoorDists = std::array<std::int64_t, 4>;
using Table = std::array<DoorDists, 4>;  // [from side][to side]
using Tables = std::unordered_map<char, Table>;

struct Room {
  char name;
  Grid recursive;
  Grid mundane;
  Table steps;  // mundane door-to-door distances
};

constexpr int Idx(Dir d) { return static_cast<int>(d); }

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

Pos DoorPos(Dir d, int m, int n) {
  switch (d) {
    case Dir::N:
      return {0, n / 2};
    case Dir::E:
      return {m / 2, n - 1};
    case Dir::S:
      return {m - 1, n / 2};
    case Dir::W:
      return {m / 2, 0};
  }
  throw std::invalid_argument("bad Dir");
}

DoorDists Bfs(const Grid& grid, Dir from) {
  const int m = static_cast<int>(grid.size());
  const int n = static_cast<int>(grid.at(0).size());

  auto walkable = [&](Pos p) {
    return p.y >= 0 && p.y < m && p.x >= 0 && p.x < n && grid[p.y][p.x] != '#';
  };

  DoorDists res;
  res.fill(kInf);

  const Pos start = DoorPos(from, m, n);
  if (!walkable(start)) {
    return res;
  }

  std::vector<std::vector<std::int64_t>> dist(
      m, std::vector<std::int64_t>(n, kInf));
  std::queue<Pos> q;
  dist[start.y][start.x] = 0;
  q.push(start);

  while (!q.empty()) {
    const auto [y, x] = q.front();
    q.pop();
    for (const auto [dy, dx] : kDelta) {
      const Pos next{y + dy, x + dx};
      if (!walkable(next) || dist[next.y][next.x] != kInf) {
        continue;
      }
      dist[next.y][next.x] = dist[y][x] + 1;
      q.push(next);
    }
  }

  for (Dir to : kDirs) {
    const auto [y, x] = DoorPos(to, m, n);
    res[Idx(to)] = dist[y][x];
  }

  return res;
}

std::unordered_map<char, Room> GetRooms(const std::vector<std::string>& lines) {
  std::unordered_map<char, Room> rooms;
  std::size_t i = 0;
  const std::size_t n = lines.size();

  while (i < n) {
    if (lines.at(i).empty()) {
      i++;
      continue;
    }

    Room current{};
    current.name = lines.at(i).at(6);
    i += 2;
    while (i < n && !lines.at(i).empty()) {
      current.recursive.push_back(lines.at(i++));
    }
    i++;
    while (i < n && !lines.at(i).empty()) {
      current.mundane.push_back(lines.at(i++));
    }
    for (Dir from : kDirs) {
      current.steps[Idx(from)] = Bfs(current.mundane, from);
    }
    rooms[current.name] = std::move(current);
  }

  return rooms;
}

bool OnSide(int side, int i, int j, int m, int n) {
  switch (static_cast<Dir>(side)) {
    case Dir::N:
      return i == 0;
    case Dir::E:
      return j == n - 1;
    case Dir::S:
      return i == m - 1;
    case Dir::W:
      return j == 0;
  }
  return false;
}

DoorDists CrossGrid(const Grid& grid, const Tables& prev, int from) {
  const int m = static_cast<int>(grid.size());
  const int n = static_cast<int>(grid.at(0).size());
  auto node = [n](int i, int j, int s) { return (i * n + j) * 4 + s; };

  std::vector<std::int64_t> dist(m * n * 4, kInf);
  using Item = std::pair<std::int64_t, int>;  // (distance, node)
  std::priority_queue<Item, std::vector<Item>, std::greater<>> pq;

  auto relax = [&](int v, std::int64_t d) {
    if (d < dist[v]) {
      dist[v] = d;
      pq.push({d, v});
    }
  };

  for (int i = 0; i < m; ++i) {
    for (int j = 0; j < n; ++j) {
      if (OnSide(from, i, j, m, n)) {
        relax(node(i, j, from), 0);
      }
    }
  }

  while (!pq.empty()) {
    const auto [d, v] = pq.top();
    pq.pop();
    if (d > dist[v]) {
      continue;
    }
    const int s = v % 4;
    const int j = (v / 4) % n;
    const int i = v / 4 / n;

    const Table& cell = prev.at(grid[i][j]);
    for (int t = 0; t < 4; ++t) {
      if (cell[s][t] != kInf) {
        relax(node(i, j, t), d + cell[s][t]);
      }
    }

    const int ni = i + kDelta[s].y;
    const int nj = j + kDelta[s].x;
    if (ni >= 0 && ni < m && nj >= 0 && nj < n) {
      relax(node(ni, nj, (s + 2) % 4), d + 1);
    }
  }

  DoorDists res;
  res.fill(kInf);
  for (int i = 0; i < m; ++i) {
    for (int j = 0; j < n; ++j) {
      for (int to = 0; to < 4; ++to) {
        if (OnSide(to, i, j, m, n)) {
          res[to] = std::min(res[to], dist[node(i, j, to)]);
        }
      }
    }
  }
  return res;
}

Tables LevelUp(const std::unordered_map<char, Room>& rooms,
               const Tables& prev) {
  Tables next;
  for (const auto& [name, room] : rooms) {
    for (int from = 0; from < 4; ++from) {
      next[name][from] = CrossGrid(room.recursive, prev, from);
    }
  }
  return next;
}

int64_t Part1(const std::unordered_map<char, Room>& rooms) {
  Tables cur;
  for (const auto& [name, room] : rooms) {
    cur[name] = room.steps;
  }

  for (int k = 0; k < 9; ++k) {
    cur = LevelUp(rooms, cur);
  }

  return cur.at(kStartRoom)[Idx(Dir::W)][Idx(Dir::E)];
}

int main() {
  try {
    const auto lines = ReadLines(kInputFile);
    const auto rooms = GetRooms(lines);
    const auto part1 = Part1(rooms);
    std::cout << "Part 1: " << part1 << '\n';
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }

  return 0;
}
