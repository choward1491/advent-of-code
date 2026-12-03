/*
** Created by Christian Howard on 12/2/26.
*/

#include <vector>
#include <fstream>
#include <iostream>
#include <string>

using Forest = std::vector<std::string>;
using Table = std::vector<std::vector<unsigned int>>;

Forest get_input(std::ifstream& file){
  Forest forest;
  std::string line;
  while(std::getline(file, line)){
    std::swap(line, forest.emplace_back());
  }
  return forest;
}

unsigned int BruteForceRectangleCorner(int r, int c, int maxr, int maxc, const Forest& f){
  if( f[r][c] != '#' ) return 0;
  unsigned int count = 0;
  // assume f[r][c] = #
  for(int rp = r+1; rp <= maxr; ++rp){
    if( f[rp][c] != '#') continue;
    // assume f[r][c] = f[rp][c] = #
    for(int cp = c+1; cp <= maxc; ++cp){
      count += (f[r][cp] == '#' && f[rp][cp] == '#');
    }
  }
  return count;
}

unsigned int BruteForceSquareCorner(int r, int c, int maxr, int maxc, const Forest& f){
  if( f[r][c] != '#' ) return 0;
  unsigned int count = 0;
  // assume f[r][c] = #
  for(int i = 1; i <= std::min(maxr - r, maxc - c); ++i){
    count += (f[r+i][c] == '#' && f[r][c+i] == '#' && f[r+i][c+i] == '#');
  }
  return count;
}

unsigned int BruteForceRotateCorner(int r, int c, int maxr, int maxc, const Forest& f){
  unsigned int count = BruteForceSquareCorner(r, c, maxr, maxc, f);
  for(int rp = r+1; rp <= maxr; ++rp){
    if( f[rp][c] != '#') continue;
    int dr = rp - r;
    // assume f[rp][c] = #
    for(int cp = c+1; cp <= maxc; ++cp){
      if( f[r][cp] != '#') continue;
      int dc = cp - c;
      // assume f[rp][c] = f[r][cp] = #
      // skip if none of the new corners for the square are feasible
      if(r + dc > maxr) continue;
      if(cp + dr > maxc) continue;
      if(rp + dc > maxr) continue;
      if(c + dr > maxc) continue;
      // increment if the new corners are a tree
      count += (f[r+dc][cp+dr] == '#' && f[rp+dc][c+dr] == '#');
    }
  }
  return count;
}

unsigned int ComputeIndividualCount(int r, int c, int maxr, int maxc, const Table& T, const Forest& f){
  // handle the cases
  if( r == maxr || c == maxc ) return 0;
  return BruteForceRotateCorner(r, c, maxr, maxc, f) + T[r+1][c] + T[r][c+1] - T[r+1][c+1];
}

Table ComputeCountTable(const Forest& f){
  int numr = f.size(), numc = f[0].size();

  // initialize the table
  Table T(numr, std::vector<unsigned int>(numc, 0));

  // populate the table via DP
  const int maxr = numr - 1;
  const int maxc = numc - 1;
  for(int r = maxr; r >= 0; --r){
    for(int c = maxc; c >= 0; --c){
      T[r][c] = ComputeIndividualCount(r, c, maxr, maxc, T, f);
    }
  }

  // return the table
  return T;
}

int main(int argc, char** argv){
  std::ifstream file("/Users/cjh/Documents/code/advent-of-code/2026/day3/input.txt");
  if( !file.is_open() ){
    std::cout << "Could not open the input file!" << std::endl;
    return -1;
  }
  Forest forest = get_input(file);
  Table counts = ComputeCountTable(forest);
  std::cout << counts[0][0] << std::endl;
  return 0;
}