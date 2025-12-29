#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <bitset>
#include <unordered_map>
#include <climits>
#include <queue>

using namespace std;

#define INPUT_FILE "input.txt"
#define BITSET_SIZE 16

vector<string> getInputLines() {
  ifstream file(INPUT_FILE);
  if (!file.is_open()) {
    cerr << "Error: Could not open input.txt" << endl;
    throw runtime_error("File open failed");
  }

  vector<string> lines;
  string line;
  while (getline(file, line)) {
    lines.push_back(line);
  }
  file.close();

  return lines;
}

vector<vector<bitset<BITSET_SIZE>>> parseLines(const vector<string>& lines) {
  vector<vector<bitset<BITSET_SIZE>>> machines;

  for (const auto& line : lines) {
    int i = 1;
    vector<bitset<BITSET_SIZE>> machine;
    bitset<BITSET_SIZE> target;
    int pos = 0;
    while(line[i] != ']') {
      if (line[i] == '#') {
        target.set(pos);
      }
      ++pos;
      ++i;
    }
    machine.push_back(target);

    while(line[i] != '{') {
      if (line[i] == '(') {
        ++i;
        bitset<BITSET_SIZE> button;
        while(line[i] != ')') {
          if (line[i] >= '0' && line[i] <= '9') {
            int num = 0;
            while(i < line.length() && line[i] >= '0' && line[i] <= '9') {
              num = num * 10 + (line[i] - '0');
              ++i;
            }
            button.set(num);
          } else {
            ++i;
          }
        }
        machine.push_back(button);
      }
      ++i;
    }
    machines.push_back(machine);
  }

  return machines;
}

int bfs(const vector<bitset<BITSET_SIZE>>& machine) {
  queue<pair<bitset<BITSET_SIZE>, int>> q;
  set<unsigned long> visited;

  q.push({0, 0});
  visited.insert(0);

  while (!q.empty()) {
    pair<bitset<BITSET_SIZE>, int> front = q.front();
    q.pop();
    bitset<BITSET_SIZE> current = front.first;
    int depth = front.second;

    for (int i = 1; i < machine.size(); ++i) {
      bitset<BITSET_SIZE> next = current ^ machine[i];

      if (next == machine[0]) return depth + 1;

      if (visited.find(next.to_ulong()) == visited.end()) {
        visited.insert(next.to_ulong());
        q.push({next, depth + 1});
      }
    }
  }

  return -1;
}

void part1(const vector<string>& lines) {
  vector<vector<bitset<BITSET_SIZE>>> machines = parseLines(lines);
  
  int res = 0;
  for (const auto& machine : machines) {
    int ans = bfs(machine);
    cout << ans << endl;
    res += ans;
  }

  cout << "Part 1: " << res << endl;
}

void part2(const vector<string>& lines) {
  

  //cout << "Part 2: " << 5 << endl;
}

int main() {
  vector<string> lines = getInputLines();

  part1(lines);
  part2(lines);

  return 0;
}