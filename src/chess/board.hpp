#pragma once
#include "piece.hpp"
#include <array>
#include <string>

class Board {
private:
  std::array<std::array<Piece, 8>,8> board;
  bool warning_flag = false;


public:
  Board();

  void initialize();
  void validate_move();
  void print_board() const;
  void print_custom(std::string text) const;
  void clean_screen() const;

  bool valid_move(std::string& start_pos, std::string& end_pos);
  std::string move_piece(std::string& positions);
};
