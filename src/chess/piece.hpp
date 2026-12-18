enum class PieceType {
  PAWN,
  KNIGHT,
  BISHOP,
  ROOK,
  QUEEN,
  KING, 
  EMPTY,
};

enum class PieceColor {
  BLACK,
  WHITE,
  NONE,
};

struct Piece {
  PieceType type;
  PieceColor color;
}; 
