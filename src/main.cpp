#include "chess/board.hpp"
#include <iostream>
#include <string>

int main(){
  Board board;
  board.initialize();
  std::string positions;

  while (1) {

    board.print_board();

    std::cout << "Please insert the initial position and the final position (or 'quit'): ";
    if (!(std::cin >> positions || positions == "quit")) {
      break;
    }
    std::cout << std::endl;

    board.move_piece(positions);
    board.clean_screen();

  }
  
}
