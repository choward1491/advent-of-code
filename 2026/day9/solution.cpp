/*
** Created by Christian Howard on 12/10/26.
*/
#include <array>
#include <vector>
#include <iostream>
#include <fstream>

enum Direction: unsigned int {
  None = 0,
  Up = 1,
  Down = 2,
  Left = 4,
  Right = 8
};
constexpr std::array<unsigned int, 9> kOppositeDir = {None, Down, Up, None, Right, None, None, None, Left};

enum TileType: unsigned int {
  Unknown = 0,
  Obstructed = 16,
  LeftRight = Left | Right,
  UpDown = Up | Down,
  BottomRight = Down | Right,
  BottomLeft = Down | Left,
  UpRight = Up | Right,
  UpLeft = Up | Left,
};

TileType GetTileType(char c) {
  switch (c) {
    case '#': return Obstructed;
    case '|': return UpDown;
    case '-': return LeftRight;
    case 'F': return BottomRight;
    case '7': return BottomLeft;
    case 'L': return UpRight;
    case 'J': return UpLeft;
    default: return Unknown;
  }
}
char GetCharFromTile(TileType t) {
  switch (t) {
    case Obstructed: return '#';
    case UpDown: return '|';
    case LeftRight: return '-';
    case BottomRight: return 'F';
    case BottomLeft: return '7';
    case UpRight: return 'L';
    case UpLeft: return 'J';
    default: return '.';
  }
}

bool AreCompatible(TileType center_tile_type, Direction dir_to_neighbor, TileType neighbor_tile_type) {
  if ( neighbor_tile_type == Unknown) return true;

  // two neighboring tiles are compatible if either they are both connecting into each other,
  // or they are both NOT connecting into each other.
  bool is_compatible = true;
  switch (center_tile_type) {
    case Obstructed: is_compatible = false; break;
    case Unknown: is_compatible = true; break;
    case LeftRight: {
      is_compatible = is_compatible && (((dir_to_neighbor == Right || dir_to_neighbor == Left) && (neighbor_tile_type & kOppositeDir[
        dir_to_neighbor])) || ((dir_to_neighbor == Up || dir_to_neighbor == Down) && !(neighbor_tile_type & kOppositeDir[
        dir_to_neighbor])));
    } break;
    case UpDown: {
      is_compatible = is_compatible && (((dir_to_neighbor == Up || dir_to_neighbor == Down) && (neighbor_tile_type & kOppositeDir[
        dir_to_neighbor])) || ((dir_to_neighbor == Right || dir_to_neighbor == Left) && !(neighbor_tile_type & kOppositeDir[
        dir_to_neighbor])));
    } break;
    case BottomRight: {
      is_compatible = is_compatible && (((dir_to_neighbor == Down || dir_to_neighbor == Right) && (neighbor_tile_type & kOppositeDir
        [dir_to_neighbor])) || ((dir_to_neighbor == Up || dir_to_neighbor == Left) && !(neighbor_tile_type & kOppositeDir
        [dir_to_neighbor])));
    } break;
    case BottomLeft: {
      is_compatible = is_compatible && (((dir_to_neighbor == Down || dir_to_neighbor == Left) && (neighbor_tile_type & kOppositeDir[
        dir_to_neighbor])) || ((dir_to_neighbor == Up || dir_to_neighbor == Right) && !(neighbor_tile_type & kOppositeDir[
        dir_to_neighbor])));
    } break;
    case UpRight: {
      is_compatible = is_compatible && (((dir_to_neighbor == Up || dir_to_neighbor == Right) && (neighbor_tile_type & kOppositeDir[
        dir_to_neighbor])) || ((dir_to_neighbor == Down || dir_to_neighbor == Left) && !(neighbor_tile_type & kOppositeDir[
        dir_to_neighbor])));
    } break;
    case UpLeft: {
      is_compatible = is_compatible && (((dir_to_neighbor == Up || dir_to_neighbor == Left) && (neighbor_tile_type & kOppositeDir[
        dir_to_neighbor])) || ((dir_to_neighbor == Down || dir_to_neighbor == Right) && !(neighbor_tile_type & kOppositeDir[
        dir_to_neighbor])));
    } break;
  }
  return is_compatible;
}

using Grid = std::vector<std::vector<TileType> >;

Grid GetInput(std::ifstream &file) {
  std::string line;
  Grid grid;
  while (std::getline(file, line)) {
    auto& row = grid.emplace_back();
    for (char c : line) {
      row.push_back(GetTileType(c));
    }
  }
  return grid;
}

std::optional<TileType> DeterminedValueIfPossible(int r, int c, int numr, int numc, const Grid &grid) {
  std::array<int, 4> xdiff = {-1, 0, 1, 0}, ydiff = {0, -1, 0, 1};
  std::array<Direction, 4> directions = {Left, Up, Right, Down};
  std::array<TileType, 4> neighbors = {Obstructed, Obstructed, Obstructed, Obstructed};
  // First populate relevant neighbor tiles
  for (int i = 0; i < 4; i++) {
    int ct = c + xdiff[i], rt = r + ydiff[i];
    if (rt >= 0 && rt < numr && ct >= 0 && ct < numc) {
      neighbors[i] = grid[rt][ct];
    }
  }

  // Work out the feasible neighbors.
  std::array<TileType, 6> all_types = {UpDown, LeftRight, BottomLeft, UpLeft, BottomRight, UpRight};
  int num_feasible = 0;
  TileType last_success = Unknown;
  for (TileType t : all_types) {
    bool is_feasible = true;

    // For type t, see if it can work with all neighbors.
    for (int i = 0; i < 4; i++) {
      is_feasible = is_feasible && AreCompatible(t, directions[i], neighbors[i]);
      if (!is_feasible) break;
    }
    if (is_feasible) {
      num_feasible++;
      last_success = t;
    }
  }

  // If only one option is feasible, then return it.
  if (num_feasible == 1) return last_success;
  //Otherwise, we do not have enough info to make a choice, so we return nullopt for now.
  return std::nullopt;
}

TileType ChooseSomeValue(int r, int c, int numr, int numc, const Grid &grid) {
  std::array<int, 4> xdiff = {-1, 0, 1, 0}, ydiff = {0, -1, 0, 1};
  std::array<Direction, 4> directions = {Left, Up, Right, Down};
  std::array<TileType, 4> neighbors = {Obstructed, Obstructed, Obstructed, Obstructed};
  // First populate relevant neighbor tiles
  for (int i = 0; i < 4; i++) {
    int ct = c + xdiff[i], rt = r + ydiff[i];
    if (rt >= 0 && rt < numr && ct >= 0 && ct < numc) {
      neighbors[i] = grid[rt][ct];
    }
  }

  // Work out the feasible neighbors.
  std::array<TileType, 6> all_types = {UpDown, LeftRight, BottomLeft, UpLeft, BottomRight, UpRight};
  int num_feasible = 0;
  TileType last_success = Unknown;
  for (TileType t : all_types) {
    bool is_feasible = true;

    // For type t, see if it can work with all neighbors.
    for (int i = 0; i < 4; i++) {
      is_feasible = is_feasible && AreCompatible(t, directions[i], neighbors[i]);
      if (!is_feasible) break;
    }
    if (is_feasible) {
      num_feasible++;
      last_success = t;
    }
  }

  // If only one option is feasible, then return it.
  return last_success;
}

bool TryMakeProgress(Grid &grid) {
  bool made_progress = false;
  int numr = grid.size(), numc = grid[0].size();
  for (int i = 0; i < numr; i++) {
    for (int j = 0; j < numc; j++) {
      if (grid[i][j] == Unknown) {
        if (auto found_type = DeterminedValueIfPossible(i, j, numr, numc, grid); found_type.has_value()) {
          grid[i][j] = found_type.value();
          made_progress = true;
        }
      }
    }
  }
  return made_progress;
}

long long IndividualTileCost(TileType t) {
  switch (t) {
    case UpDown: return 2;
    case LeftRight: return 3;
    case BottomRight: return 5;
    case BottomLeft: return 7;
    case UpRight: return 11;
    case UpLeft: return 13;
    default: return 0;
  }
}

long long PrintCost(const Grid &grid) {
  long long print_cost = 0;
  for (int r = 0; r < grid.size(); r++) {
    for (int c = 0; c < grid[r].size(); c++) {
      print_cost += (1 + r + 1000*c)*IndividualTileCost(grid[r][c]);
    }
  }
  return print_cost;
}

void PrintGrid(const Grid &grid) {
  for (const auto& row: grid) {
    for (TileType t : row) {
      std::cout << GetCharFromTile(t);
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;
}

void HillClimbing(const Grid& grid) {

}


int main(int argc, char **argv) {
  std::ifstream file("/Users/cjh/Documents/code/advent-of-code/2026/day9/input.txt");
  if (!file.is_open()) {
    std::cout << "Could not open the input file!" << std::endl;
    return -1;
  }
  Grid grid = GetInput(file);
  //PrintGrid(grid);

  // Part 1: Try to fill out the grid as much as possible.
  while (TryMakeProgress(grid)) {
  }
  PrintGrid(grid);
  std::cout << PrintCost(grid) << std::endl;

  // Part 2: Complete the circuit.

  return 0;
}
