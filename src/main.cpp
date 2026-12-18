#include "chess/board.hpp"
#include <iostream>
#include <string>
#include <unistd.h>

int main(){
  Board board;
  board.initialize();
  std::string positions, errors = "";


  board.clean_screen();
  while (1) {

    board.print_board();

    board.print_custom(errors);
    std::cout << "Please insert the initial position and the final position (or 'quit'): ";
    if (!(std::cin >> positions) || positions == "quit") {
      break;
    }
    std::cout << std::endl;

    errors = board.move_piece(positions);
    //sleep(3);
    board.clean_screen();



  }
  
}
