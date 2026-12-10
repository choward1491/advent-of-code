/*
** Created by Christian Howard on 12/7/26.
*/
#include <queue>
#include <stack>
#include <queue>
#include <vector>
#include <fstream>
#include <iostream>
#include <array>
#include <optional>
#include <unordered_map>
#include <armadillo>
#include <cassert>

struct OnlyOne {
  int n_id;
  std::array<int, 2> diff = {-1, -1};
};

struct OnlyTwo {
  int n_id[2] = {0};
};

struct Vertex {
  std::string id;
  std::vector<OnlyOne> single_in_neighbor_case;
  std::vector<OnlyTwo> double_in_neighbor_case;
  std::vector<int> in_neighbors;
  std::vector<int> out_neighbors;
  std::array<int, 2> coordinate = {0, 0};
  bool unset_coord = true;
};

// Expect this to be a DAG
struct Graph {
  std::unordered_map<std::string, int> names_to_ids;
  std::vector<Vertex> vertices;
};

int SkipOne(int pos) {
  return pos + 1;
}
int SkipNum(int pos, int num) {
  return pos + num;
}
int SkipSpace(int pos, const std::string &input) {
  while (input[pos] == ' ') { ++pos; }
  return pos;
}
int ReadNumber(int pos, const std::string &input, int &num) {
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
int ReadCoordinate(int pos, const std::string &input, std::array<int, 2> &coordinate) {
  int signs[2] = {1, 1};
  if (input[pos] == '-') {
    signs[0] = -1;
    pos = SkipOne(pos);
  } else if (input[pos] == '+') {
    pos = SkipOne(pos);
  }
  int num = 0;
  pos = ReadNumber(pos, input, num); // read first number
  coordinate[0] = signs[0] * num;
  pos = SkipOne(pos); // skip ,
  if (input[pos] == '-') {
    signs[1] = -1;
    pos = SkipOne(pos);
  } else if (input[pos] == '+') {
    pos = SkipOne(pos);
  }
  pos = ReadNumber(pos, input, num);
  coordinate[1] = signs[1] * num;
  return pos;
}
int ReadName(int pos, const std::string &input, std::string &name) {
  while (input[pos] >= 'A' && input[pos] <= 'Z') {
    name.push_back(input[pos]);
    ++pos;
  }
  return pos;
}
int SkipString(int pos, const std::string &input) {
  while (input[pos] >= 'a' && input[pos] <= 'z') { ++pos; }
  return pos;
}
int HandleAtCase(int pos, const std::string &input, Graph &graph, int name_id) {
  pos = SkipNum(pos, 3); // skip "at " substring
  pos = ReadCoordinate(pos, input, graph.vertices[name_id].coordinate);
  graph.vertices[name_id].unset_coord = false;
  pos = SkipSpace(pos, input);
  return pos;
}
void AddNameAsInNeighborForId(int id, Graph &graph, const std::string &neighbor_name, int &id_counter) {
  // grab neighbors ID, or add it if it does not exist yet.
  int nid = 0;
  auto it = graph.names_to_ids.find(neighbor_name);
  if (it != graph.names_to_ids.end()) {
    nid = it->second;
  } else {
    nid = id_counter++;
    graph.names_to_ids[neighbor_name] = nid;
    graph.vertices.emplace_back().id = neighbor_name;
  }

  // add neighbors[i] as an in-neighbor
  graph.vertices[id].in_neighbors.push_back(nid);
  graph.vertices[nid].out_neighbors.push_back(id);
}
int HandleBetweenCase(int pos, const std::string &input, Graph &graph, int name_id, int &id_counter) {
  pos = SkipNum(pos, 8); // skip "between " substring
  std::array<std::string, 2> neighbors; // strings for two neighbors
  pos = ReadName(pos, input, neighbors[0]);
  pos = SkipNum(pos, 5); // skip " and " substring
  pos = ReadName(pos, input, neighbors[1]);
  pos = SkipSpace(pos, input);

  // add the neighbors as in-neighbors
  OnlyTwo info;
  for (int i = 0; i < 2; ++i) {
    AddNameAsInNeighborForId(name_id, graph, neighbors[i], id_counter);
    info.n_id[i] = graph.names_to_ids[neighbors[i]];
  }
  graph.vertices[name_id].double_in_neighbor_case.push_back(info);

  return pos;
}
int HandleRelativeCase(int pos, const std::string &input, Graph &graph, int name_id, int &id_counter) {
  OnlyOne info;
  pos = ReadCoordinate(pos, input, info.diff);
  pos = SkipNum(pos, 6); // skip " from " substring
  std::string neighbor;
  pos = ReadName(pos, input, neighbor);
  AddNameAsInNeighborForId(name_id, graph, neighbor, id_counter);
  info.n_id = graph.names_to_ids[neighbor];
  graph.vertices[name_id].single_in_neighbor_case.push_back(info);

  return pos;
}
Graph ReadGraphFromFile(std::ifstream &file) {
  std::string input;
  Graph graph;
  std::string name;
  int vertex_id = 0;
  while (std::getline(file, input)) {
    //std::cout << input << std::endl;
    int pos = 0;
    // Parse the input in a standard way.
    while (pos < input.size()) {
      pos = ReadName(pos, input, name);

      int name_id = 0;
      auto it = graph.names_to_ids.find(name);
      if (it != graph.names_to_ids.end()) {
        name_id = it->second;
      } else {
        name_id = vertex_id++;
        graph.names_to_ids[name] = name_id;
        graph.vertices.emplace_back().id = name;
      }

      pos = SkipNum(pos, 4); // skip " is " substring
      switch (input[pos]) {
        case 'b': // between case
        {
          pos = HandleBetweenCase(pos, input, graph, name_id, vertex_id);
        }
        break;
        case 'a': // at case
        {
          pos = HandleAtCase(pos, input, graph, name_id);
        }
        break;
        default: // the +/- case
        {
          pos = HandleRelativeCase(pos, input, graph, name_id, vertex_id);
        }
      }

      // clear so it can be used later.
      name.clear();
    }
    input.clear();
  }
  return graph;
}

// After part 2, this is technically not perfect.
std::array<int, 2> EvaluateVertex(int id, Graph &graph) {
  std::stack<int> frontier;
  std::vector<bool> processed(graph.vertices.size(), false);
  std::vector<int> x_locations(graph.vertices.size());
  std::vector<int> y_locations(graph.vertices.size());
  frontier.push(id);
  while (!frontier.empty()) {
    int v = frontier.top();
    if (processed[v]) {
      frontier.pop();
      continue;
    }
    std::vector<int> &in_neighbors = graph.vertices[v].in_neighbors;
    bool all_complete = true;
    for (int i = 0; i < in_neighbors.size(); ++i) {
      if (!processed[in_neighbors[i]]) {
        frontier.push(in_neighbors[i]);
        all_complete = false;
      }
    }
    if (!all_complete) { continue; }

    // evaluate based on in-neighbors
    if (in_neighbors.empty()) {
      x_locations[v] = graph.vertices[v].coordinate[0];
      y_locations[v] = graph.vertices[v].coordinate[1];
    } else if (in_neighbors.size() == 1) {
      int n_id = in_neighbors[0];
      x_locations[v] = graph.vertices[v].coordinate[0] + x_locations[n_id];
      y_locations[v] = graph.vertices[v].coordinate[1] + y_locations[n_id];
    } else {
      int n_id[2] = {in_neighbors[0], in_neighbors[1]};
      x_locations[v] = (x_locations[n_id[0]] + x_locations[n_id[1]]) / 2;
      y_locations[v] = (y_locations[n_id[0]] + y_locations[n_id[1]]) / 2;
    }

    // mark the vertex as processed and remove from the frontier
    processed[v] = true;
    frontier.pop();
  }

  return {x_locations[id], y_locations[id]};
}

std::vector<std::array<int, 2>> SolveForAllValues(Graph & graph) {
  int num_vertices = graph.vertices.size();

  // collect data to build system
  std::vector<int> row_locations; row_locations.reserve(num_vertices);
  std::vector<int> col_locations; col_locations.reserve(num_vertices);
  std::vector<int> values; values.reserve(num_vertices);
  std::vector<int> x_rhs; values.reserve(num_vertices);
  std::vector<int> y_rhs; values.reserve(num_vertices);
  int count = 0; // corresponds to the row in the resulting system
  for (int i = 0; i < num_vertices; ++i) {
    const Vertex& v = graph.vertices[i];

    // add all constraints of the form <var0> = <position>
    if ( !v.unset_coord ) {
      row_locations.push_back(count++);
      col_locations.push_back(i);
      values.push_back(1);
      x_rhs.push_back(v.coordinate[0]);
      y_rhs.push_back(v.coordinate[1]);
    }

    // add all constraints of the form <var0> = <var1> + <diff-vector>
    if ( !v.single_in_neighbor_case.empty() ) {
      for (const OnlyOne& info: v.single_in_neighbor_case ) {
        row_locations.push_back(count);
        col_locations.push_back(i);
        values.push_back(1);
        row_locations.push_back(count++);
        col_locations.push_back(info.n_id);
        values.push_back(-1);
        x_rhs.push_back(info.diff[0]);
        y_rhs.push_back(info.diff[1]);
      }
    }

    // add all constraints of the form <var0> = (1/2) ( <var1> + <var2> )
    if ( !v.double_in_neighbor_case.empty() ) {
      for (const OnlyTwo& info: v.double_in_neighbor_case ) {
        row_locations.push_back(count);
        col_locations.push_back(i);
        values.push_back(2);
        row_locations.push_back(count);
        col_locations.push_back(info.n_id[0]);
        values.push_back(-1);
        row_locations.push_back(count++);
        col_locations.push_back(info.n_id[1]);
        values.push_back(-1);
        x_rhs.push_back(0);
        y_rhs.push_back(0);
      }
    }
  }
  // set the final number of constraints, since this will be the
  // number of rows in the resulting system of equations.
  int num_constraints = count;

  // build system
  // could have used a sparse matrix, but whatever.
  arma::mat A(num_constraints, num_vertices, arma::fill::zeros);
  arma::vec X(num_constraints, arma::fill::zeros);
  arma::vec Y(num_constraints, arma::fill::zeros);
  for (int i = 0; i < row_locations.size(); ++i) {
    A(row_locations[i], col_locations[i]) = values[i];
  }
  for (int i = 0; i < num_constraints; ++i) {
    X(i) = x_rhs[i];
    Y(i) = y_rhs[i];
  }

  // solve the (potentially underdetermined) systems for the x and y positions.
  arma::vec Px = arma::solve(A, X);
  arma::vec Py = arma::solve(A, Y);

  // extract solution
  std::vector<std::array<int, 2>> output(num_vertices);
  for (int i = 0; i < num_vertices; ++i) {
    output[i] = {static_cast<int>(std::round(Px(i))), static_cast<int>(std::round(Py(i)))};
  }

  return output;
}

int main(int argc, char **argv) {
  std::ifstream file("/Users/cjh/Documents/code/advent-of-code/2026/day7/input.txt");
  if (!file.is_open()) {
    std::cout << "Could not open the input file!" << std::endl;
    return -1;
  }
  Graph graph = ReadGraphFromFile(file);
  std::cout << "Finished Reading Graph from file!" << std::endl;

  // Part 1: Want to evaluate the value of SHOVEL, which should be possible via a DFS
  std::cout << "Starting part 1" << std::endl;
  std::array<int, 2> pos = EvaluateVertex(graph.names_to_ids["SHOVEL"], graph);
  std::cout << pos[0] << "," << pos[1] << "\n" << std::endl;

  // Part 2: Want location of X
  // After trying to call `EvaluateVertex`, it became clear that there are some variables
  // that X depends on that never get directly assigned a value. This means that we will
  // need to use the linear relationships between variables to compute their positions.
  // Fortunately, we can do this by just formulating a linear system over all the constraints
  // that we've been handed. Even if the system is underdetermined, we can extract a correct
  // value for X since it is bound to have a unique value, even if other variables do not.
  std::cout << "Starting part 2" << std::endl;
  std::vector<std::array<int, 2>> solution = SolveForAllValues(graph);
  int idX = graph.names_to_ids["X"];
  std::cout << solution[idX][0] << "," << solution[idX][1] << std::endl;

  return 0;
}
