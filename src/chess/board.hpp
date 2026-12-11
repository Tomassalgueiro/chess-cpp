#pragma once
#include "piece.hpp"
#include <array>
#include <string>

class Board {
private:
  std::array<std::array<Piece, 8>,8> board;

public:
  Board();

  void initialize();
  void move_piece(std::string start_pos, std::string end_pos);
  void validate_move();
  void print_board() const;
  void clean_screen() const;
};
