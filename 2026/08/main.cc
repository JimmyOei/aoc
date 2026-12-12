#include <algorithm>
#include <climits>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

constexpr const char* kInputFile = "input.txt";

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
  std::string s = lines[0].substr(6);
  int pw_start = std::stoi(lines[1].substr(16));
  int pw_length = std::stoi(lines[2].substr(17));
  std::size_t s_done_length = pw_start + pw_length;

  std::size_t i = 1;
  while (s.size() < s_done_length) {
    auto s_append = s.substr(i - 1, i);
    std::reverse(s_append.begin(), s_append.end());
    s.append(s_append);
    i++;
  }

  return s.substr(pw_start - 1, pw_length);
}

std::string Part2(const std::vector<std::string>& lines) {
  std::string s = lines[0].substr(6);
  long long n = s.size();
  long long pw_start = 100000000000000 + std::stoi(lines[1].substr(16));
  int pw_length = std::stoi(lines[2].substr(17));
  std::string res;

  for (int i = 0; i < pw_length; i++) {
    long long p = pw_start - 1 + i;
    while (p >= n) {
      long long k = 0;
      long long L_prev = n;
      while (L_prev + (k + 1) <= p) {
        k++;
        L_prev += k;
      }
      k++;
      long long o = p - L_prev;
      p = 2 * k - 2 - o;
    }
    res += s.at(p);
  }

  return res;
}

int main() {
  try {
    const auto lines = ReadLines(kInputFile);
    const auto& part1 = Part1(lines);
    std::cout << "Part 1: " << part1 << '\n';
    const auto& part2 = Part2(lines);
    std::cout << "Part 2: " << part2 << '\n';
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }

  return 0;
}