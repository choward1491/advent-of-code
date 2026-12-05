/*
** Created by Christian Howard on 12/4/26 at 10:02 PM
*/

#include <optional>
#include <stack>
#include <vector>
#include <fstream>
#include <iostream>
#include <unordered_set>
#include <set>

enum OpType{
  Number = 0,
  Multiply,
  Divide,
  Convert,
  Oct,
  Backspace
};

std::string_view OpName(OpType type){
  switch(type){
    case Number: return "Number";
    case Multiply: return "Multiply";
    case Divide: return "Divide";
    case Convert: return "Convert";
    case Oct: return "Oct";
    case Backspace: return "Backspace";
  }
}

struct Op {
  OpType type;
  int number;
  int turn_into;
};

int SkipOne(int pos){
  return pos + 1;
}
int SkipSpace(int pos, const std::string& input){
  while(input[pos] == ' '){++pos;}
  return pos;
}
int ReadNumber(int pos, const std::string& input, int& num){
  auto valid = [](char c){
    return (c >= '0' && c <= '9') || c == ' ';
  };
  num = 0;
  while(valid(input[pos])){
    if( input[pos] == ' ') {++pos; continue; }
    num = 10*num + (input[pos] - '0');
    ++pos;
  }
  return pos;
}
int SkipString(int pos, const std::string& input){
  auto valid = [](char c){
    return (c >= 'a' && c <= 'z') || c == ' ';
  };
  while(valid(input[pos++])){}
  return pos;
}
std::vector<Op> GetOperations(std::ifstream& file){
  std::string input;
  std::getline(file, input);
  std::vector<Op> operations;
  int pos = 0;
  // Parse the input in a standard way.
  while(pos < input.size()){
    if( input[pos] == '['){
      pos = SkipOne(pos); // skip [
      pos = SkipSpace(pos, input);
      char c = input[pos];
      switch(c){
        case '*':{
          pos = SkipOne(pos); // skip *
          int num = 0;
          pos = ReadNumber(pos, input, num);
          operations.push_back(Op{.type=Multiply, .number=num});
        } break;
        case '/':{
          pos = SkipOne(pos); // skip /
          int num = 0;
          pos = ReadNumber(pos, input, num);
          operations.push_back(Op{.type=Divide, .number=num});
        }break;
        case 'o':{
          pos = SkipString(pos, input); // skip oct
          operations.push_back(Op{.type=Oct});
        }break;
        case 'b':{
          pos = SkipString(pos, input); // skip bksp
          operations.push_back(Op{.type=Backspace});
        }break;
        default:{
          int num1 = 0;
          pos = ReadNumber(pos, input, num1);
          if( input[pos] == '-') {
            pos = SkipOne(SkipOne(pos)); // skip ->
            int num2 = 0;
            pos = ReadNumber(pos, input, num2);
            operations.push_back(Op{.type=Convert, .number=num1, .turn_into=num2});
          }else{
            operations.push_back(Op{.type=Number, .number=num1});
          }
        }
      }
    }else{
      ++pos;
    }
  }
  return operations;
}
int ConvertDigit(int num, int from_digit, int to_digit) {
  int new_number = 0;
  int mult = 1;
  if ( num == 0 && from_digit == 0 ) return to_digit;
  while (num > 0) {
    int digit = num % 10;
    if ( digit == from_digit ) { digit = to_digit; }
    new_number = digit * mult + new_number;
    mult *= 10;
    num = num / 10;
  }
  return new_number;
}
int ToOct(int num) {
  int new_number = 0;
  int mult = 1;
  while (num > 0) {
    int oct = num % 8;
    new_number = oct * mult + new_number;
    mult *= 10;
    num = num / 8;
  }
  return new_number;
}

// Let an operation tree be a directed tree where vertices are integers and directed edges
// are marked with the operation used to take the tail integer value and produce the value
// at its head. A path in this tree corresponds to a sequence of button presses, with the
// final vertex of this path being the end value obtained after that sequence of buttons.
//
// State represents the integer and depth of a vertex in this tree. We will use this structure
// to explore the implicit tree spanning the sequence of button presses.
struct State {
  int depth = 0;
  int number = 0;
};
void ComputeNumberOfPossibilities(int max_depth, const std::vector<Op>& operations, std::set<int>& distinct_values, std::optional<std::function<bool(int)>> is_valid = std::nullopt) {

  // Track vertices visited as a function of value and depth in the tree so that
  // we can use this info to prune paths as we explore.
  std::set<std::pair<int, int>> visited_cases;

  // Indicate if we have a filter passed in or not.
  bool no_filter = !is_valid.has_value();

  // We explore the true of possible button sequences in a depth-first search manner,
  // pruning paths as we go that will not give any new information.
  std::stack<State> states;
  states.push(State{0, 0});
  distinct_values.insert(0);
  while (!states.empty()) {
    State current_state = states.top(); states.pop();
    int cnum = current_state.number;
    int cdepth = current_state.depth;

    // Skip if we've seen this number before, as the numbers it can produce will have been seen before.
    if ( visited_cases.contains({cnum, cdepth}) ) { continue; }

    // Do not advance further if we have hit the max depth already,
    // assuming we have no filter. If we have a filter, then we must
    // allow for arbitrary depth to visit all possible numbers.
    if ( no_filter && cdepth == max_depth ) {continue;}

    // Try every button operation.
    for (Op op : operations) {
      State new_state;
      new_state.depth = cdepth + 1;
      switch(op.type) {
        case Number: {
            new_state.number = 10*cnum + op.number;
        } break;
        case Multiply: {
          new_state.number = cnum * op.number;
        } break;
        case Divide: {
          new_state.number = cnum / op.number;
        } break;
        case Convert: {
          new_state.number = ConvertDigit(cnum, op.number, op.turn_into);
        } break;
        case Oct: {
          new_state.number = ToOct(cnum);
        } break;
        case Backspace: {
          new_state.number = cnum / 10;
        } break;
      }

      // If we added the filter, then we allow arbitrary depth. This implies
      // that if we produce a number we have seen before, then we can prune
      // exploring this path.
      if ( !no_filter && distinct_values.contains(new_state.number) ) continue;

      // If we have no filter or the number we've produced is filtered as valid,
      // then we explore this value and mark it as visited.
      if ( no_filter || is_valid.value()(new_state.number) ) {
        distinct_values.insert(new_state.number);
        states.push(new_state);
      }
    }

    // mark this state as visited:
    visited_cases.insert({cnum, cdepth});
  }
}

int main(int argc, char** argv){
  std::ifstream file("/Users/cjh/Documents/code/advent-of-code/2026/day5/input.txt");
  if( !file.is_open() ){
    std::cout << "Could not open the input file!" << std::endl;
    return -1;
  }
  std::vector<Op> operations = GetOperations(file);

  // Compute the number of distinct values that can be formed by these operations.
  bool part1 = false;
  std::set<int> distinct_values;
  if ( part1 ) {
    ComputeNumberOfPossibilities(3, operations, distinct_values);
  }else {
    ComputeNumberOfPossibilities(3, operations, distinct_values, [](int num) {
      return num < 10000;
    });
  }

  // Curious about number of distinct values
  std::cout << distinct_values.size() << std::endl;

  // Compute and output sum for the challenge answer.
  int sum = 0;
  for (int num: distinct_values) {
    sum += num;
  }
  std::cout << "sum = " << sum << std::endl;


  return 0;
}