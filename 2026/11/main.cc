#include <algorithm>
#include <climits>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <optional>
#include <ranges>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

constexpr const char* kInputFile = "input.txt";

enum class Op { kAdd, kSubtract };

enum class Cmp { kLess, kGreater };

struct Condition {
  Cmp cmp;
  int64_t y;

  bool Check(const int64_t& acc) const {
    if (cmp == Cmp::kLess) {
      return acc < y;
    }
    return acc > y;
  }
};

struct Instruction {
  Op op;
  int64_t x;
  std::optional<Condition> condition;

  void Apply(int64_t& acc) const {
    if (!condition.has_value() || condition->Check(acc)) {
      if (op == Op::kAdd) {
        acc = acc + x;
      } else {
        acc = x - acc;
      }
    }
  }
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

std::vector<Instruction> GetInstructions(
    const std::vector<std::string>& lines) {
  std::vector<Instruction> instructions;

  for (const auto& line : lines) {
    std::istringstream ss(line);
    std::string acc, eq, lhs, op, rhs;
    ss >> acc >> eq >> lhs >> op >> rhs;

    Instruction inst{};
    if (op == "+") {
      inst.op = Op::kAdd;
      inst.x = std::stoll(rhs);
    } else {
      inst.op = Op::kSubtract;
      inst.x = std::stoll(lhs);
    }

    std::string if_kw, acc2, cmp, y;
    if (ss >> if_kw >> acc2 >> cmp >> y) {
      inst.condition =
          Condition{cmp == ">" ? Cmp::kGreater : Cmp::kLess, std::stoll(y)};
    }
    instructions.push_back(inst);
  }

  return instructions;
}

int64_t Part1(const std::vector<Instruction>& instructions) {
  int64_t acc = 2026;

  for (const auto& inst : instructions) {
    inst.Apply(acc);
  }

  return acc;
}

int64_t Part2(const std::vector<Instruction>& instructions) {
  std::vector<std::pair<int64_t, int64_t>> candidates;
  candidates.push_back({2026, 2026});

  for (const auto& inst : std::views::reverse(instructions)) {
    std::vector<std::pair<int64_t, int64_t>> next;
    for (auto [s, e] : candidates) {
      int64_t ns = (inst.op == Op::kAdd) ? s - inst.x : inst.x - e;
      int64_t ne = (inst.op == Op::kAdd) ? e - inst.x : inst.x - s;

      if (!inst.condition) {
        next.push_back({ns, ne});
        continue;
      }

      int64_t y = inst.condition->y;
      if (inst.condition->cmp == Cmp::kLess) {
        next.push_back({ns, std::min(ne, y - 1)});  // ran:     p <  y
        next.push_back({std::max(s, y), e});        // skipped: v >= y
      } else {
        next.push_back({std::max(ns, y + 1), ne});  // ran:     p >  y
        next.push_back({s, std::min(e, y)});        // skipped: v <= y
      }
    }

    std::sort(next.begin(), next.end());
    std::vector<std::pair<int64_t, int64_t>> merged;
    for (auto [s, e] : next) {
      if (s > e) {
        continue;
      }
      if (!merged.empty() && s <= merged.back().second + 1) {
        merged.back().second = std::max(merged.back().second, e);
      } else {
        merged.push_back({s, e});
      }
    }
    candidates = std::move(merged);
  }

  int64_t res = 0;
  for (const auto& [s, e] : candidates) {
    res += e - s + 1;
  }

  return res;
}

int main() {
  try {
    const auto lines = ReadLines(kInputFile);
    const auto instructions = GetInstructions(lines);
    const auto part1 = Part1(instructions);
    std::cout << "Part 1: " << part1 << '\n';
    const auto part2 = Part2(instructions);
    std::cout << "Part 2: " << part2 << '\n';
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }

  return 0;
}