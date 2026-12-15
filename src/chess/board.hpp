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
  void print_board() const;
  void print_custom(std::string text) const;
  void clean_screen() const;

  bool move_pawn(int start_col, int start_row, int end_col, int end_row);
  bool validate_move(PieceType curr_piece, int start_col, int start_row, int end_col, int end_row);
  std::string move_piece(std::string& positions);
};
