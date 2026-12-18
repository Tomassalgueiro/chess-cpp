#include "board.hpp"
#include <iostream>

Board::Board() {
  initialize();
}

char toChar(Piece piece){

    switch (piece.type) {
        case PieceType::PAWN:
            return piece.color == PieceColor::WHITE ? 'P' : 'p';

        case PieceType::KNIGHT:
            return piece.color == PieceColor::WHITE ? 'N' : 'n';

        case PieceType::BISHOP:
            return piece.color == PieceColor::WHITE ? 'B' : 'b';

        case PieceType::ROOK:
            return piece.color == PieceColor::WHITE ? 'R' : 'r';

        case PieceType::QUEEN:
            return piece.color == PieceColor::WHITE ? 'Q' : 'q';

        case PieceType::KING:
            return piece.color == PieceColor::WHITE ? 'K' : 'k';

        case PieceType::EMPTY:
            return '.';
    }

    return '?';
}

void Board::initialize() {

  for (auto &row : board) {
    row.fill({PieceType::EMPTY, PieceColor::NONE});
  }
  
  // line 7 and 2 will have only pawns
  for (size_t i = 0; i < board.size(); i++) {
    board[6][i] = {PieceType::PAWN, PieceColor::BLACK};
    board[1][i] = {PieceType::PAWN, PieceColor::WHITE};  
  }
      
  // line 8 and 1 will be literally the same order, r n b q k b n r
  // is hardcoded ok? ig
  board[7][0] = {PieceType::ROOK, PieceColor::BLACK};   board[0][0] = {PieceType::ROOK, PieceColor::WHITE};  
  board[7][1] = {PieceType::KNIGHT, PieceColor::BLACK}; board[0][1] = {PieceType::KNIGHT, PieceColor::WHITE}; 
  board[7][2] = {PieceType::BISHOP, PieceColor::BLACK}; board[0][2] = {PieceType::BISHOP, PieceColor::WHITE}; 
  board[7][3] = {PieceType::QUEEN, PieceColor::BLACK};  board[0][3] = {PieceType::QUEEN, PieceColor::WHITE}; 
  board[7][4] = {PieceType::KING, PieceColor::BLACK};   board[0][4] = {PieceType::KING, PieceColor::WHITE};  
  board[7][5] = {PieceType::BISHOP, PieceColor::BLACK}; board[0][5] = {PieceType::BISHOP, PieceColor::WHITE}; 
  board[7][6] = {PieceType::KNIGHT, PieceColor::BLACK}; board[0][6] = {PieceType::KNIGHT, PieceColor::WHITE}; 
  board[7][7] = {PieceType::ROOK, PieceColor::BLACK};   board[0][7] = {PieceType::ROOK, PieceColor::WHITE};  
}

void Board::print_board() const {

  for (size_t i = board.size(); i > 0; i--) {
    std::cout << i << " " << " ";
    for (size_t j = 0; j < board[i - 1].size(); j++) {
      std::cout << toChar(board[i - 1][j]) << " ";
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;
  std::cout << "   a b c d e f g h" << std::endl << std::endl;

}

void Board::print_custom(std::string text) const {
  std::cout << text << std::endl;
}

void Board::clean_screen() const {
  std::cout << "\033[H\033[J";
}

// verify if the pawn is able to move
//
// thoughts -> if pawn is on initial position can move twice, otherwise it cant
// if there is a piece on diagonal it can move there and "eat it"
bool Board::move_pawn(int start_col, int start_row, int end_col, int end_row){

	Piece pawn = board[start_row][start_col];
	Piece final_pos = board[end_row][end_col];

	bool isEmpty = final_pos.type == PieceType::EMPTY;	
	PieceColor piece_color  = final_pos.color;	

	// row == 2
	if (pawn.color == PieceColor::WHITE && start_col == end_col) {
		// can move 2 squares up
		if (start_row == 1) {	
			return start_row - end_row > -3 && start_row - end_row <= -1 && isEmpty ; 
		}
		// can only move 1 up
		else {
			return start_row - end_row == -1 && isEmpty; 
		}
	}
	else if (pawn.color == PieceColor::BLACK && start_col == end_col){ 
		// can move 2 squares down 
		if (start_row == 6) {
			return start_row - end_row < 3 && start_row - end_row >= 1 && isEmpty; 
		}
		else {
			return start_row - end_row == 1 && isEmpty; 
		}
	}
	// piece eating
	else if (pawn.color == PieceColor::WHITE && start_col - end_col == 1 || start_col - end_col == -1) {
			return start_row - end_row == -1 && !isEmpty && pawn.color != piece_color; 

	}
	else if (pawn.color == PieceColor::BLACK && start_col - end_col == 1 || start_col - end_col == -1) {
			return start_row - end_row == 1 && !isEmpty && pawn.color != piece_color; 
	}

	return false;
}

// knight can move anywhere as there is no block on where the piece can or cannot go
// it can be tricky as a knight can't go EVERYWHERE always, otherwise it would just leave the table
//
// to make a "common rule" movement is either 2 rows and 1 col or 1 col and 2 rows, we PRAY that places outside the board is handled by the initial movement function
bool Board::move_knight(int start_col, int start_row, int end_col, int end_row){

	Piece knight = board[start_row][start_col];
	Piece final_pos = board[end_row][end_col];

	// this code is so ahh, but hey it works idc
	if (start_col - end_col == -1 && start_row - end_row == -2 && knight.color != final_pos.color){ return true;}
	if (start_col - end_col == -1 && start_row - end_row == 2 && knight.color != final_pos.color){ return true;}
	if (start_col - end_col == 1 && start_row - end_row == -2 && knight.color != final_pos.color){ return true;}
	if (start_col - end_col == 1 && start_row - end_row == 2 && knight.color != final_pos.color){ return true;}
	if (start_col - end_col == -2 && start_row - end_row == -1 && knight.color != final_pos.color){ return true;}
	if (start_col - end_col == -2 && start_row - end_row == 1 && knight.color != final_pos.color){ return true;}
	if (start_col - end_col == 2 && start_row - end_row == -1 && knight.color != final_pos.color){ return true;}
	if (start_col - end_col == 2 && start_row - end_row == 1 && knight.color != final_pos.color){ return true;}

	return false;
}

bool Board::move_rook(int start_col, int start_row, int end_col, int end_row){

	Piece rook = board[start_row][start_col];
	Piece final_pos = board[end_row][end_col];

	bool same_col = start_col == end_col;
	bool same_row = start_row == end_row;
	bool temp = same_col ^ same_row;

	// XOR is really usefull here as it's same col or same row never both never none
	if (same_col ^ same_row){
		// row wil be moving
		if (same_col){			
			// moving up
			if (start_row < end_row){
				for (int i = start_row + 1; i <= end_row; i++){
					if (board[i][start_col].type != PieceType::EMPTY){
						return false;
					}
				}
				return true;
			}
			// moving up
			else {
				for (int i = start_row - 1; i >= end_row; i--){
					if (board[i][start_col].type != PieceType::EMPTY){
						return false;
					}
				}
				return true;

			}
		}	
		//col will be moving
		if (same_row){			
			// moving right 
			if (start_col < end_col){
				for (int i = start_col + 1; i <= end_col; i++){
					if (board[start_row][i].type != PieceType::EMPTY){
						return false;
					}
				}
				return true;
			}
			// moving right 
			else {
				for (int i = start_col - 1; i >= end_col; i--){
					if (board[start_row][i].type != PieceType::EMPTY){
						return false;
					}
				}
				return true;
			}
		}
	}
	return false; 
}

bool Board::move_bishop(int start_col, int start_row, int end_col, int end_row){

}

bool Board::validate_move(Piece curr_piece, int start_col, int start_row, int end_col, int end_row){

	bool result = false;

	switch (curr_piece.type) {
	    case PieceType::PAWN:
	        result = move_pawn(start_col, start_row, end_col, end_row); 
		break;

	    case PieceType::KNIGHT:
	        result = move_knight(start_col, start_row, end_col, end_row); 
		break;

	    case PieceType::BISHOP:
		result = false;
		break;

	    case PieceType::ROOK:
		result = move_rook(start_col, start_row, end_col, end_row);
		break;

	    case PieceType::QUEEN:
		result = false;
		break;

	    case PieceType::KING:
		result = false;
		break;

	    case PieceType::EMPTY:
		result = false;
		break;
	}

	std::cout << "result: " << result << std::endl;
	return result;
}

// we will simplify the moves as, the user inputs the piece to move and wher to move to
// TODO: add function to show possible moves
std::string Board::move_piece(std::string& positions) {

	if (positions.size() < 4 || positions.size() > 6){ 
		return "Invalid input for move!";
	}

	int start_col = positions[0] - 'a';
	int start_row = positions[1] - '1';

	int end_col = positions[2] - 'a';
	int end_row = positions[3] - '1';

	if (start_col > 7 || start_row > 7 || end_col > 7 || end_row > 7) {
		return "Index out of bounds";
	}

	Piece curr_piece = board[start_row][start_col];

	// empty pieces are not pieces, therefore can't move
	if (curr_piece.type == PieceType::EMPTY) {
		warning_flag = true;
		return "Can't move empty piece";
	} 

	std::cout << "validating move" << std::endl;
	bool isValid = validate_move(curr_piece, start_col, start_row, end_col, end_row);
	std::cout << "move is " << isValid << std::endl;

	if (isValid) {
		board[end_row][end_col] = board[start_row][start_col];
		board[start_row][start_col] = {PieceType::EMPTY, PieceColor::NONE};
		return "Great success"; 
	}

	return "Invalid move"; 
}
