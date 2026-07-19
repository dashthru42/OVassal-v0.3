// board representation, bitboards

#ifndef POSITION_H
#define POSITION_H

#include <cstdint>
#include <string_view>

using Board = std::uint64_t;

namespace FEN_DEBUG {
	inline constexpr std::string_view start_post = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
	inline constexpr std::string_view kiwipete = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";
	inline constexpr std::string_view enPaCas = "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1";
	inline constexpr std::string_view deep6 = "8/P1k5/K7/8/8/8/8/8 w - - 0 1";
}


enum squareMappings
	{
	
	a1 = 0, b1, c1, d1, e1, f1, g1, h1, 
	a2, b2, c2, d2, e2, f2, g2, h2, 
	a3, b3, c3, d3, e3, f3, g3, h3, 
	a4, b4, c4, d4, e4, f4, g4, h4, 
	a5, b5, c5, d5, e5, f5, g5, h5, 
	a6, b6, c6, d6, e6, f6, g6, h6, 
	a7, b7, c7, d7, e7, f7, g7, h7, 
	a8, b8, c8, d8, e8, f8, g8, h8 = 63, 

	max_squares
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
	RAY_SOUTHWEST
};

enum Colour {
	WHITE,
	BLACK
};

enum Pieces {
	PAWN,
	KNIGHT,
	BISHOP,
	ROOK,
	QUEEN,
	KING,

	NONE
};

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
 
void set_start_position(Position& b);
Board side_occupation(const Position& position, Colour colour);
Board total_occupation(const Position& position);


#endif
