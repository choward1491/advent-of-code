/*
** Created by Christian Howard on 12/1/26.
*/

#include <vector>
#include <optional>
#include <array>
#include <iostream>
#include <fstream>

bool number_is_already_top_three(int number, const std::array<std::optional<int>, 3>& top_three){
  for(const std::optional<int>& value: top_three){
    if(value == std::nullopt || value.value() != number) continue;
    if(value.value() == number) return true;
  }
  return false;
}
int index_of_current_worst(const std::array<std::optional<int>, 3>& top_three, const std::vector<unsigned int>& current_freqs ){
  int idx = -1;
  unsigned int worst_freq = 0;
  for(int i = 0; i < 3; ++i){
    if( top_three[i] == std::nullopt ){ return i; }
    unsigned int ith_freq = current_freqs[top_three[i].value()];
    if( idx < 0 || ith_freq < worst_freq){
      idx = i;
      worst_freq = ith_freq;
    }
  }
  return idx;
}

int index_of_current_best(const std::array<std::optional<int>, 3>& top_three, const std::vector<unsigned int>& current_freqs ){
  int idx = -1;
  unsigned int best_freq = 0;
  for(int i = 0; i < 3; ++i){
    if( top_three[i] == std::nullopt ){ return i; }
    unsigned int ith_freq = current_freqs[top_three[i].value()];
    if( idx < 0 || ith_freq > best_freq){
      idx = i;
      best_freq = ith_freq;
    }
  }
  return idx;
}

std::vector<int> read_input(std::ifstream& in){
  int number;
  std::vector<int> numbers;
  numbers.reserve(200);
  while(in >> number){
    numbers.push_back(number);
  }
  return std::move(numbers);
}

int update_top_three(int number, int current_worst, const std::vector<unsigned int>& current_freqs, std::array<std::optional<int>, 3>& top_three){
  if(!number_is_already_top_three(number, top_three)) {
    if (top_three[current_worst]==std::nullopt) {
      top_three[current_worst] = number;
    } else {
      unsigned int new_freq = current_freqs[number];
      unsigned int worst_freq = current_freqs[top_three[current_worst].value()];
      if (new_freq > worst_freq) {
        top_three[current_worst] = number;
      }
    }
  }
  return index_of_current_worst(top_three, current_freqs);
}

int update_worst_three(int number, int current_worst, const std::vector<unsigned int>& current_freqs, std::array<std::optional<int>, 3>& top_three){
  if(!number_is_already_top_three(number, top_three)) {
    if (top_three[current_worst]==std::nullopt) {
      top_three[current_worst] = number;
    } else {
      unsigned int new_freq = current_freqs[number];
      unsigned int worst_freq = current_freqs[top_three[current_worst].value()];
      if (new_freq < worst_freq) {
        top_three[current_worst] = number;
      }
    }
  }
  return index_of_current_best(top_three, current_freqs);
}

int main(int argc, char** argv){

  //std::vector<int> numbers = {1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 999, 999, 999, 999, 999, 208, 4, 4, 4, 4};
  std::ifstream file("/Users/cjh/Documents/code/advent-of-code/2026/day1/input.txt");
  if(!file.is_open()){
    std::cout << "could not open input file" << std::endl;
    return -1;
  }
  std::vector<int> numbers = read_input(file);
  std::array<std::optional<int>, 3> top_three;
  std::vector<unsigned int> freq(1000, 0);
  int current_worst = 0;
  for(int number: numbers){
    freq[number]++;
    //current_worst = update_top_three(number, current_worst, freq, top_three);
  }
  for(int i = 0; i < 1000; ++i){
    //current_worst = update_top_three(i, current_worst, freq, top_three);
    if( freq[i] < 1) continue;
    current_worst = update_worst_three(i, current_worst, freq, top_three);
  }
  std::cout << "hello" << std::endl;
  for(int i = 0; i < 3; ++i){
    if( top_three[i] == std::nullopt){
      std::cout << "top_three[" << i << "] is nullopt" << std::endl;
    }else{
      std::cout << "top_three[" << i << "] = " << top_three[i].value() << std::endl;
    }
  }

  unsigned int m = top_three[0].value() * top_three[1].value() * top_three[2].value();
  std::cout << "output multiplication is " << m << std::endl;

  return 0;
}