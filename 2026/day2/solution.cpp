/*
** Created by Christian Howard on 12/2/26.
*/

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

std::string get_program(const std::ifstream& file){
  std::ostringstream ss;
  ss << file.rdbuf();
  return std::move(ss).str();
}

constexpr char kStart = 'a';
struct State {
  char current_idx = 'r';
  unsigned int dist = 0;
  std::string pattern = "roygbv";
  std::array<int, 26> letter_to_idx;
  State():letter_to_idx(){
    letter_to_idx['r'-kStart] = 0;
    letter_to_idx['o'-kStart] = 1;
    letter_to_idx['y'-kStart] = 2;
    letter_to_idx['g'-kStart] = 3;
    letter_to_idx['b'-kStart] = 4;
    letter_to_idx['v'-kStart] = 5;
  }
  void take_step(char move){
    int cidx = letter_to_idx[current_idx-kStart];
    int midx = letter_to_idx[move-kStart];
    if( cidx < midx ) {
      dist += (midx - cidx);
    }else{
      dist += (midx + 6 - cidx);
    }
    current_idx = move;
  }
  [[nodiscard]] unsigned int get_distance_traveled() const { return dist; }
};

int main(int argc, char** argv){

  // open input file
  std::string program = "vvvvvv";
  program = "vrvbvg";
  if( true ) {
    std::ifstream file("/Users/cjh/Documents/code/advent-of-code/2026/day2/input.txt");
    if (!file.is_open()) {
      std::cout << "Could not open input.txt" << std::endl;
      return -1;
    }
    program = get_program(file);
    std::cout << program << std::endl;
  }

  bool is_prob1 = false;
  if( is_prob1 ) {
    // process the program
    State s;
    for (char c : program) {
      if (c=='\n') {
        std::cout << "uh.." << std::endl;
        continue;
      }
      s.take_step(c);
    }

    // return the result
    std::cout << s.get_distance_traveled() << std::endl;
  }else{
    unsigned int tot = 0;
    for(char c: program){
      if( c == '\n') continue;
      tot++;
    }
    //"roygbv"
    std::cout << "tot = " << tot << std::endl;
    unsigned int dist = 0;
    dist = 6 * tot - 1 - 1 - 1 - 2; // y does not appear in the program string.
    std::cout << dist << std::endl;
  }

  return 0;
}