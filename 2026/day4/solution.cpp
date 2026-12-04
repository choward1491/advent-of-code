/*
** Created by Christian Howard on 12/3/26.
*/
#include <vector>
#include <fstream>
#include <iostream>
#include <string>
#include <optional>

std::vector<std::string> get_input(std::ifstream& file){
  std::vector<std::string> barcodes;
  std::string line;
  while(std::getline(file, line)){
    std::swap(line, barcodes.emplace_back());
  }
  return barcodes;
}

std::string get_input_large_barcode(std::ifstream& file){
  std::vector<std::string> barcodes;
  std::string line, output;
  while(std::getline(file, line)){
    for(char c: line){
      output.push_back(c);
    }
  }
  return output;
}

bool SymbolsAreFeasible(const std::string& barcode, int start_idx, int spacing){
  std::optional<char> forced_char;
  // check that the group of symbols lining up with start_idx can all be set to a single character
  for(int i = start_idx; i < barcode.size(); i += spacing){
    if( barcode[i] == '?' ) continue;
    if( forced_char.has_value() && forced_char.value() != barcode[i]){
      return false;
    }
    if( !forced_char.has_value() ){
      forced_char = barcode[i];
    }
  }
  return true;
}
bool BarcodeIsReproducibleAtSizeK(const std::string& barcode, int k){
  // If any group of symbols cannot coexist as a shared symbol, then
  // the barcode is not reproducible with a size k signature.
  for(int i = 0; i < k; ++i){
    if( !SymbolsAreFeasible(barcode, i, k) ) return false;
  }
  return true;
}
unsigned int SmallestBarcodeSize(const std::string& barcode){
  unsigned int smallest_size = barcode.size();

  // Starting from the smallest size possible, incrementally check if
  // the barcode is reproducible at a given size and if so, return this size.
  // Note that we return the smallest size that works.
  for(int k = 1; k <= barcode.size(); ++k){
    if( BarcodeIsReproducibleAtSizeK(barcode, k)){
      smallest_size = k;
      break;
    }
  }
  return smallest_size;
}

int main(int argc, char** argv){
  std::ifstream file("/Users/cjh/Documents/code/advent-of-code/2026/day4/input.txt");
  if( !file.is_open() ){
    std::cout << "Could not open the input file!" << std::endl;
    return -1;
  }
  bool is_part1 = false;
  if( is_part1 ) {
    std::vector<std::string> barcodes = get_input(file);
    unsigned int total_instructions = 0;
    for (const std::string &barcode : barcodes) {
      total_instructions += SmallestBarcodeSize(barcode);
    }
    std::cout << total_instructions << std::endl;
  }else{
    std::string long_barcode = get_input_large_barcode(file);
    std::cout << SmallestBarcodeSize(long_barcode) << std::endl;
  }
  return 0;
}