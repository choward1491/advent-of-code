/*
** Created by Christian Howard on 12/8/26.
*/

#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <cmath>

struct Input {
  std::string seed;
  long long start = 0;
  int length = 1;
};

int SkipNum(int pos, int num) {
  return pos + num;
}
template<typename Number>
int ReadNumber(int pos, const std::string &input, Number &num) {
  auto valid = [](char c) {
    return (c >= '0' && c <= '9');
  };
  num = 0;
  while (valid(input[pos])) {
    num = 10 * num + (input[pos] - '0');
    ++pos;
  }
  return pos;
}
int ReadName(int pos, const std::string &input, std::string &name) {
  while (input[pos] >= 'a' && input[pos] <= 'z') {
    name.push_back(input[pos]);
    ++pos;
  }
  return pos;
}
int ReadUpUntilColon(int pos, const std::string &input) {
  while (input[pos] != ':') {
    ++pos;
  }
  return pos;
}

Input GetInput(std::ifstream& file) {
  Input input;
  std::string line;
  {// get seed
    getline(file, line);
    int pos = 0;
    pos = ReadUpUntilColon(pos, line);
    pos = SkipNum(pos, 2);
    pos = ReadName(pos, line, input.seed);
  }
  {// get password start
    getline(file, line);
    int pos = 0;
    pos = ReadUpUntilColon(pos, line);
    pos = SkipNum(pos, 2);
    pos = ReadNumber(pos, line, input.start);
  }
  {// get password length
    getline(file, line);
    int pos = 0;
    pos = ReadUpUntilColon(pos, line);
    pos = SkipNum(pos, 2);
    pos = ReadNumber(pos, line, input.length);
  }
  return input;
}

std::string GeneratePassword(const Input &input) {
  std::string result = input.seed;

  // Let's upper bound the number of steps and the space needed for
  long long x = input.seed.length();
  long long y = input.start + (input.length - 1);
  long long k = static_cast<double>(std::ceil(std::sqrt(2 * std::abs(y - x))));
  result.reserve(x + k*(k+1)/2);

  // build the string
  int idx = 0;
  for (int i = 1; i <= k; ++i) {
    for (int j = i-1; j >= 0; --j) {
      result.push_back(result[idx + j]);
    }
    ++idx;
    if ( result.length() > y ) {
      break;
    }
  }

  // extract the password.
  std::string password;
  for (long long i = input.start-1; i < input.start - 1 + input.length; ++i) {
    password.push_back(result[i]);
  }

  return password;
}
struct ChunkPos {
  long long chunk_idx = 0;
  long long offset = 0;
};
ChunkPos GetChunkPos(long long idx, const Input &input) {
  ChunkPos result;
  const long long k = std::floor( 0.5 + std::sqrt( 0.25 + 2 * (idx - input.seed.length() - 1)) );
  result.chunk_idx = k;
  long long start = input.seed.length() + (k*(k-1))/2 + 1;
  result.offset = idx - start;
  return result;
}
char FindSymbol(long long idx, const Input &input) {
  // has O(loglog(idx)) runtime, since recurrence runtime is
  // represented by recurrence T(idx) = T(sqrt(idx)) + O(1)
  while ( idx > input.seed.length() ) {
    ChunkPos chunk = GetChunkPos(idx, input);
    idx = 2*chunk.chunk_idx - 1 - chunk.offset;
  }
  return input.seed[idx-1]; // subtract 1 since math was done assuming 1-indexed array
}
std::string GeneratePasswordFast(const Input &input) {

  // extract the password.
  // runs in O(L loglog(m)) time, where L = input.length and m = input.start + L
  std::string password;
  for (long long i = input.start; i < input.start + input.length; ++i) {
    password.push_back(FindSymbol(i, input));
  }

  return password;
}

int main(int argc, char** argv) {
  std::ifstream file("/Users/cjh/Documents/code/advent-of-code/2026/day8/input.txt");
  if (!file.is_open()) {
    std::cout << "Could not open the input file!" << std::endl;
    return -1;
  }
  Input input = GetInput(file);
  std::cout << "Finished Reading Graph from file!" << std::endl;

  // Part 1: generate password
  std::string password = GeneratePassword(input);
  std::cout << "Password: " << password << std::endl;

  // Part 2: generate password with large offset
  input.start += 100000000000000;
  std::string password2 = GeneratePasswordFast(input);
  std::cout << "Password: " << password2 << std::endl;

  return 0;
}