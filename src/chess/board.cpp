#include "board.hpp"
#include <iostream>

Board::Board() {
  initialize();
}

void Board::initialize() {

  for (auto &row : board) {
    row.fill(".");
  }
  
  // line 7 and 2 will have only pawns
  for (size_t i = 0; i < board.size(); i++) {
    board[6][i] = "p";
    board[1][i] = "P";  
  }
      
  // line 8 and 1 will be literally the same order, r n b q k b n r
  // is hardcoded ok? ig
  board[7][0] = "r";  board[0][0] = "R"; 
  board[7][1] = "n";  board[0][1] = "N"; 
  board[7][2] = "b";  board[0][2] = "B"; 
  board[7][3] = "q";  board[0][3] = "Q"; 
  board[7][4] = "k";  board[0][4] = "K"; 
  board[7][5] = "b";  board[0][5] = "B"; 
  board[7][6] = "n";  board[0][6] = "N"; 
  board[7][7] = "r";  board[0][7] = "R"; 
}

void Board::print() const {

  for (size_t i = board.size(); i > 0; i--) {
    std::cout << i << " " << " ";
    for (size_t j = 0; j < board[i - 1].size(); j++) {
      std::cout << board[i - 1][j] << " ";
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;
  std::cout << "   a b c d e f g h" << std::endl;  
}
