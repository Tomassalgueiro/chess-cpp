#pragma once
#include "piece.hpp"
#include <array>
#include <string>

class Board {
private:
  std::array<std::array<std::string, 8>,8> board;

public:
  Board();

  void initialize();
  void print() const;
};
