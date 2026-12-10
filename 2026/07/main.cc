#include <charconv>
#include <climits>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

constexpr const char* kInputFile = "input.txt";

struct Coord {
  int x;
  int y;
};

struct Point {
  std::string id;
  Coord coord;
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

std::string Part1(const std::vector<std::string>& lines) {
  std::unordered_map<std::string, Coord> points;

  std::vector<bool> seen(lines.size());
  while (!points.contains("SHOVEL")) {
    for (std::size_t i = 0; i < lines.size(); i++) {
      if (seen.at(i)) {
        continue;
      }
      const auto& line = lines.at(i);

      // at
      auto at_pos = line.find("at");
      if (at_pos != std::string::npos) {
        std::string id = line.substr(0, line.find(' '));
        int x = 0;
        auto r = std::from_chars(line.data() + at_pos + 3,
                                 line.data() + line.size(), x);
        int y = 0;
        r = std::from_chars(r.ptr + 1, line.data() + line.size(), y);

        // std::cout << id << " " << x << " " << y << '\n';
        points[id] = {.x = x, .y = y};
        seen[i] = true;
        continue;
      }

      // from
      auto from_pos = line.find("from");
      if (from_pos != std::string::npos) {
        std::string from_id = line.substr(from_pos + 5, line.size());
        if (!points.contains(from_id)) {
          continue;
        }

        auto first_space_pos = line.find(' ');
        std::string id = line.substr(0, first_space_pos);
        int dx = 0;
        auto rdx = std::from_chars(line.data() + first_space_pos + 5,
                                   line.data() + line.size(), dx);
        if (line.at(first_space_pos + 4) == '-') {
          dx = -dx;
        }
        int dy = 0;
        std::from_chars(rdx.ptr + 2, line.data() + line.size(), dy);
        if (line.at((rdx.ptr - line.data()) + 1) == '-') {
          dy = -dy;
        }

        // std::cout << id << " " << from_id << " " << dx << " " << dy << '\n';
        points[id] = {.x = points.at(from_id).x + dx,
                      .y = points.at(from_id).y + dy};
        seen[i] = true;
        continue;
      }

      // between
      auto between_pos = line.find("between");
      if (between_pos != std::string::npos) {
        auto and_pos = line.find("and");
        std::string id2 =
            line.substr(between_pos + 8, (and_pos - 1) - (between_pos + 8));
        std::string id3 = line.substr(and_pos + 4);
        if (!points.contains(id2) || !points.contains(id3)) {
          continue;
        }

        std::string id1 = line.substr(0, line.find(' '));
        // std::cout << id1 << " " << id2 << " " << id3 << '\n';
        points[id1] = {
            .x = (points.at(id2).x + points.at(id3).x) / 2,
            .y = (points.at(id2).y + points.at(id3).y) / 2,
        };
        seen[i] = true;
      }
    }
  }

  return std::to_string(points["SHOVEL"].x) + "," +
         std::to_string(points["SHOVEL"].y);
}

std::string Part2(const std::vector<std::string>& lines) {
  return "Python for part 2";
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