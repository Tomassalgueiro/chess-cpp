#pragma once
#include "piece.hpp"
#include <array>

class Board {
private:
  std::array<std::array<Piece, 8>,8> board;

public:
  Board();

  void initialize();
  void print() const;
};
