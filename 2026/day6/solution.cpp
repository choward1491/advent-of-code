/*
** Created by Christian Howard on 12/5/26.
*/
#include <algorithm>
#include <fstream>
#include <iostream>
#include <vector>
#include <set>
#include <unordered_set>
#include <map>
#include <cmath>
#include <queue>
#include <cassert>

struct Graph {
  int num_vertices;
  std::vector<int> local_id_to_actual;
  std::unordered_map<int, int> actual_to_local_id;
  std::vector<std::unordered_set<int> > edges;
};

struct Edge {
  int src = -1, dst = -1;
};
int SkipOne(int pos) {
  return pos + 1;
}
int SkipSpace(int pos, const std::string &input) {
  while (input[pos] == ' ') { ++pos; }
  return pos;
}
int ReadNumber(int pos, const std::string &input, int &num) {
  auto valid = [](char c) {
    return (c >= '0' && c <= '9') || c == ' ';
  };
  num = 0;
  while (valid(input[pos])) {
    if (input[pos] == ' ') {
      ++pos;
      continue;
    }
    num = 10 * num + (input[pos] - '0');
    ++pos;
  }
  return pos;
}
Graph ReadGraphFromFile(std::ifstream &file) {
  std::string input;
  std::vector<Edge> edges;
  while (std::getline(file, input)) {
    int pos = 0;
    // Parse the input in a standard way.
    while (pos < input.size()) {
      int src = -1;
      pos = ReadNumber(pos, input, src);
      pos = SkipSpace(pos, input);
      pos = SkipOne(pos); // skip -
      while (input[pos] != '\n') {
        int dst = -1;
        pos = ReadNumber(pos, input, dst);
        edges.push_back(Edge{.src = src, .dst = dst});
        pos = SkipSpace(pos, input);
        if (input[pos] == ',') { pos = SkipOne(pos); } else { break; }
      }
      pos = SkipSpace(pos, input); // skip \n
    }
  }

  // Find largest vertex index and then form the largest square value that corresponds to that.
  std::set<int> unique_ids;
  for (const Edge &e : edges) {
    unique_ids.insert(e.src);
    unique_ids.insert(e.dst);
  }

  // Build graph using edges
  Graph graph;
  graph.num_vertices = unique_ids.size() + 1;
  graph.local_id_to_actual.resize(graph.num_vertices);
  graph.local_id_to_actual[0] = 0;
  graph.actual_to_local_id[0] = 0;
  int counter = 1;
  for (int id : unique_ids) {
    graph.local_id_to_actual[counter] = id;
    graph.actual_to_local_id[id] = counter++;
  }
  graph.edges.resize(graph.num_vertices);
  for (const Edge &e : edges) {
    int src = graph.actual_to_local_id[e.src];
    int dst = graph.actual_to_local_id[e.dst];
    graph.edges[src].insert(dst);
    graph.edges[dst].insert(src);
  }
  // identify corners
  std::vector<int> corner_ids;
  corner_ids.reserve(4);
  for (int i = 1; i < graph.num_vertices; ++i) {
    if (graph.edges[i].size() == 2) corner_ids.push_back(i);
  }
  assert(corner_ids.size() == 4);
  // add dummy vertex at the beginning that connects to the corners
  for (int idx : corner_ids) {
    graph.edges[0].insert(idx);
    graph.edges[idx].insert(0);
  }
  return graph;
}

std::vector<int> ComputeDistance(int src, const Graph &graph) {
  std::vector<bool> visited(graph.num_vertices, false);
  std::vector<int> dist(graph.num_vertices, 0);
  std::queue<int> frontier;
  frontier.push(src);
  visited[0] = true;
  while (!frontier.empty()) {
    int v = frontier.front();
    frontier.pop();
    for (int neighbor : graph.edges[v]) {
      if (visited[neighbor]) continue;
      frontier.push(neighbor);
      dist[neighbor] = dist[v] + 1;
      visited[neighbor] = true;
    }
  }
  return dist;
}

struct Pos {
  int x = 0, y = 0;
  bool operator==(const Pos &pos) const {
    return x == pos.x && y == pos.y;
  }
  bool operator<(const Pos &pos) const {
    return x < pos.x || (x == pos.x && y < pos.y);
  }
  Pos operator+(const Pos& pos) const {
    return Pos{.x = x + pos.x, .y = y + pos.y};
  }
  Pos operator-(const Pos& pos) const {
    return Pos{.x = x - pos.x, .y = y - pos.y};
  }
};

// 2 by 2 matrix
struct Matrix22 {
  std::array<std::array<double, 2>, 2> entries{0}; // row major
  Pos operator*(const Pos& p) const {
    return Pos{.x = static_cast<int>(std::round(entries[0][0] * p.x + entries[0][1] * p.y)),
      .y = static_cast<int>(std::round(entries[1][0] * p.x + entries[1][1] * p.y)) };
  }
};
std::vector<Pos> ComputePoses(const Graph &graph) {
  std::vector<bool> processed(graph.num_vertices, false);
  std::vector<bool> added(graph.num_vertices, false);
  std::vector<Pos> coordinates(graph.num_vertices);
  std::queue<int> frontier;

  // find a corner.
  int corner_idx = -1;
  for (int i = 0; i < graph.num_vertices; ++i) {
    if ( graph.edges[i].size() == 2 ) {
      corner_idx = i; break;
    }
  }
  assert(corner_idx >= 0);
  processed[corner_idx] = true;
  added[corner_idx] = true;

  { // set the neighbors of our corner vertex to (1,0) and (0,1) arbitrarily
    // and add them to the frontier.
    bool set_first_coord = false;
    for (int idx: graph.edges[corner_idx]) {
      if ( !set_first_coord ) {
        coordinates[idx] = Pos{.x = 1, .y = 0};
        set_first_coord = true;
      }else {
        coordinates[idx] = Pos{.x = 0, .y = 1};
      }
      processed[idx] = true;
      added[idx] = true;
    }
  }

  // Update the frontier
  for (int idx: graph.edges[corner_idx]) {
    for (int neighbor: graph.edges[idx]) {
      if ( added[neighbor] ) continue;
      frontier.push(neighbor);
      added[neighbor] = true;
    }
  }

  // starting from the neighbors of our chosen corner, fill out the coordinates
  // of the rest of our grid so we have a proper embedding.
  std::vector<int> processed_neighbors;
  processed_neighbors.reserve(4);
  while (!frontier.empty()) {
    int v = frontier.front(); frontier.pop();

    // Obtain the list of neighbors that have already been processed.
    for (int idx: graph.edges[v]) {

      // keep track of procesed neighbors
      if ( processed[idx] ) processed_neighbors.push_back(idx);
      else {

        // any neighbors that have not already been added to the frontier
        // should also be added and marked as put in the frontier
        if ( !added[idx] ) {
          frontier.push(idx);
          added[idx] = true;
        }
      }
    }

    // There should be only two disjoint cases, either we have exactly one
    // or exactly 2 previously processed neighbors.
    if ( processed_neighbors.size() == 1) {
      // This case means the point is along an edge radiating out of the (0,0) coordinate,
      // so we only need to look at the previously processed position to know how to set it.
      Pos prev_pos = coordinates[processed_neighbors[0]];
      if ( prev_pos.x == 0 ) coordinates[v] = Pos{.x = prev_pos.x, .y = prev_pos.y + 1};
      else {
        coordinates[v] = Pos{.x = prev_pos.x + 1, .y = prev_pos.y};
      }
    }else {
      // Using the two previously set neighbors, this coordinate is a corner of a box decided
      // by finding the max of all the coordinates (due to how we chose our origin).
      Pos prev_pos1 = coordinates[processed_neighbors[0]];
      Pos prev_pos2 = coordinates[processed_neighbors[1]];
      coordinates[v] = Pos{.x = std::max(prev_pos1.x, prev_pos2.x), .y = std::max(prev_pos1.y, prev_pos2.y)};
    }

    // mark vertex v as processed
    processed[v] = true;

    // clear processed neighbors list.
    processed_neighbors.clear();
  }
  return coordinates;
}

int main(int argc, char **argv) {
  std::ifstream file("/Users/cjh/Documents/code/advent-of-code/2026/day6/input.txt");
  if (!file.is_open()) {
    std::cout << "Could not open the input file!" << std::endl;
    return -1;
  }
  Graph graph = ReadGraphFromFile(file);
  std::cout << "Finished Reading Graph from file!" << std::endl;
  int width_num_verts = static_cast<int>(std::round(std::sqrt(graph.num_vertices - 1)));

  // print graph to sanity check
  bool do_print = false;
  if (do_print) {
    std::cout << graph.num_vertices << std::endl;
    for (int i = 0; i < graph.num_vertices; ++i) {
      std::cout << "vertex(" << i << ") neighbors: ";
      for (int neighbor : graph.edges[i]) {
        std::cout << neighbor << " ";
      }
      std::cout << std::endl;
    }
  }

  // compute shortest path from dummy 0 vertex attached to corners;
  // the idea is that the center should be the vertex with a maximal distance,
  // or more precisely the vertex that is exactly (wifth_num_verts) away from 0.
  std::vector<int> dist = ComputeDistance(0, graph);
  std::cout << "Finished computing distance vector" << std::endl;

  // look for the vertex whose shortest distance to this dummy vertex 0 is exactly (width_num_verts);
  int center = -1;
  for (int i = 0; i < graph.num_vertices; ++i) {
    if (dist[i] == width_num_verts) {
      center = graph.local_id_to_actual[i];
      break;
    }
  }
  std::cout << "Center ID is " << center << std::endl;

  // Part 2:
  // Assume the following lights must end up at the listed coordinate positions:
  // - The light with ID 1 goes at coordinates (47,30).
  // - The light with ID 2 goes at coordinates (29,59).
  // - The light with ID 3 goes at coordinates (56,35).
  //
  // We wish to know the position of light with ID 2026.
  Pos p1_des = Pos{.x = 47, .y = 30};
  Pos p2_des = Pos{.x = 29, .y = 59};
  Pos p3_des = Pos{.x = 56, .y = 35};

  // Remove connectivity related to dummy vertex 0.
  for (int idx: graph.edges[0]) {
    graph.edges[idx].erase(0);
  }
  graph.edges[0].clear();

  // We will fix one of the corners as the (0, 0) coordinate and make its two non-dummy neighbors
  // the (0, 1) and (1, 0) coordinates and use this to compute an initial embedding for the grid graph.
  std::vector<Pos> coordinates = ComputePoses(graph);

  // Then we compute the affine transformation needed to produce the desired coordinates for IDs 1, 2, and 3.
  Pos p1 = coordinates[graph.actual_to_local_id[1]];
  Pos p2 = coordinates[graph.actual_to_local_id[2]];
  Pos p3 = coordinates[graph.actual_to_local_id[3]];

  // Found the affine transformation on paper using the above
  // coordinates (too lazy to incorporate linear algebra package):
  Matrix22 matrix;
  matrix.entries[0] = {-1, 0}; // row 0
  matrix.entries[1] = {0, -1}; // row 1
  Pos translation = p1_des;
  auto transformation = [p1, translation, matrix](const Pos& p)->Pos {
    return (matrix * (p - p1)) + translation;
  };

  // transform p2026 to its final coordinate to submit.
  Pos final2026 = transformation(coordinates[graph.actual_to_local_id[2026]]);
  std::cout << "Final position for ID 2026 is (" << final2026.x << ", " << final2026.y << ")" << std::endl;

  return 0;
}
