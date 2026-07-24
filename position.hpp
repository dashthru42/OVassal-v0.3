// board representation, bitboards

#ifndef POSITION_HPP
#define POSITION_HPP

#include <cstdint>
#include <string_view>


using Board = std::uint64_t;

namespace FEN_DEBUG {
	inline constexpr std::string_view start_pos = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
	inline constexpr std::string_view kiwipete = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";
	inline constexpr std::string_view enPaCas = "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1";
	inline constexpr std::string_view deep6 = "8/P1k5/K7/8/8/8/8/8 w - - 0 1";
  inline constexpr std::string_view pinDebug = "8/2r3b1/8/2P1P3/8/2K1N2q/8/8 w - - 0 1";
  inline constexpr std::string_view betterPinDebug = "1k6/2r3b1/3Q4/2P1P3/8/2K1N2q/8/8 w - - 0 1";
};

enum Colour {	WHITE, BLACK };

struct Position
{
	Board pieces[2][6] = {};

	Colour sideToMove = WHITE;

	int halfmoveClock = 0;

	int fullMove = 1;

	int enPassantSquare = -1;

	bool whiteKingCastle = false;
	bool whiteQueenCastle = false;
	bool blackKingCastle = false;
	bool blackQueenCastle = false;

};

enum moveKind {

  QUIET, CAPTURE, DOUBLE_PAWNPUSH, CASTLE_KING, CASTLE_QUEEN,
  EN_PASSANT,
  KNIGHTPROMO, ROOKPROMO, BISHOPPROMO, QUEENPROMO,
  KNIGHTPROMO_CAPTURE, ROOKPROMO_CAPTURE, BISHOPPROMO_CAPTURE, QUEENPROMO_CAPTURE,

  maxKind

};

struct Move {

    int from;
    int to;
    moveKind legen = QUIET;

};

enum class Direction {
	//set direction constants for rays and other purposes
	NORTH = 8,
	SOUTH = -8,
	EAST = 1,
	WEST = -1,
	NORTHEAST = 9,
	NORTHWEST = 7,
	SOUTHEAST = -7,
	SOUTHWEST = -9
};

enum RayDirection {
	RAY_NORTH,
	RAY_SOUTH,
 	RAY_EAST,
	RAY_WEST,
	RAY_NORTHEAST,
	RAY_NORTHWEST,
	RAY_SOUTHEAST,
	RAY_SOUTHWEST,

  maxdir
};

enum Pieces {	PAWN, KNIGHT, BISHOP,ROOK, QUEEN, KING, NONE };

//swapped for dark terminal rendering
enum class pieceChar : char32_t {
    WhiteKing   = U'♚', // 0x265A
    WhiteQueen  = U'♛', // 0x265B
    WhiteRook   = U'♜', // 0x265C
    WhiteBishop = U'♝', // 0x265D
    WhiteKnight = U'♞', // 0x265E
    WhitePawn   = U'♟', // 0x265F

    BlackKing   = U'♔', // 0x2654
    BlackQueen  = U'♕', // 0x2655
    BlackRook   = U'♖', // 0x2656
    BlackBishop = U'♗', // 0x2657
    BlackKnight = U'♘', // 0x2658
    BlackPawn   = U'♙'  // 0x2659
};

void set_start_position(Position& b);
Board side_occupation(const Position& position, Colour colour);
Board total_occupation(const Position& position);

bool is_piece_attacked(int square, Colour friendly, Colour attacker);


#endif
