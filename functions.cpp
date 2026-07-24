#include "functions.hpp"
#include "position.hpp"
#include "attacks.hpp"
#include <cctype>
#include <sstream>
#include <cassert>

int getLSB(Board board) {
		if(board == 0) return -1;
		else {
			return std::countr_zero(board);
		}
}

int getMSB(Board board) {
	if(board == 0) return -1;
	else{
			return 63 - __builtin_clzll(board);
		}
}

bool isSquareOccupied(Board board, int square) {
   return (board & (1ULL << square)) != 0;
}

std::string u8Encode(char32_t code)
{
    std::string out;

    if (code < 0x80) {
        out += static_cast<char>(code);
    }
    else if (code < 0x800) {
        out += static_cast<char>(0xC0 | (code >> 6));
        out += static_cast<char>(0x80 | (code & 0x3F));
    }
    else if (code < 0x10000) {
        if (code >= 0xD800 && code <= 0xDFFF)
            return u8Encode(0xFFFD);
        out += static_cast<char>(0xE0 | (code >> 12));
        out += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (code & 0x3F));
    }
    else if (code <= 0x10FFFF) {
        out += static_cast<char>(0xF0 | (code >> 18));
        out += static_cast<char>(0x80 | ((code >> 12) & 0x3F));
        out += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (code & 0x3F));
    }
    else {
        return u8Encode(0xFFFD);
    }
    return out;
}

Position setFEN(std::string_view fen) {

		Position board {};

		//although default initialised, to be safe in debug vers.
		for(int colour = Colour::WHITE; colour < 2; ++colour){
			for(int piecetype = Pieces::PAWN; piecetype < Pieces::NONE; ++piecetype) {
				board.pieces[colour][piecetype] = 0;
			}
		}

		std::istringstream parsed{std::string(fen)};
		std::string placement, side_plays, castling, enPassant, halfmove, fullmove;
		parsed >> placement >> side_plays >> castling >> enPassant >> halfmove >> fullmove;

		if(side_plays.contains('w')){
			board.sideToMove = WHITE;
		}
		else {
				board.sideToMove = BLACK;
			}

		for(const auto& ch : castling) {
			switch(ch){
				case 'K':        board.whiteKingCastle = true; break;
				case 'Q':        board.whiteQueenCastle = true; break;
				case 'k':        board.blackKingCastle = true; break;
				case 'q':        board.blackQueenCastle = true; break;
					default:       break;
			}
		}

		if(enPassant.contains('-')) {
			board.enPassantSquare = -1;
		} else {
        int epFile = enPassant[0] - 'a';
        int epRank = enPassant[1] - '1';
        board.enPassantSquare = epRank * 8 + epFile;
    }

		board.halfmoveClock = stoi(halfmove);

		board.fullMove = stoi(fullmove);

		int rank = 7, file = 0;

		for(auto const& ch : placement){
			if(ch == '/'){
				--rank;
				file = 0;
				continue;
			}
			if(std::isdigit(static_cast<unsigned char>(ch))) {
				file += ch - '0';
				continue;
			}

			int square = (rank * 8) + file;
			Board bitmask = 1ULL << square;

				switch(ch){

				case 'p':    board.pieces[BLACK][PAWN] |= bitmask; break;
				case 'P':    board.pieces[WHITE][PAWN] |= bitmask; break;
				case 'N':    board.pieces[WHITE][KNIGHT] |= bitmask; break;
				case 'n':    board.pieces[BLACK][KNIGHT] |= bitmask; break;
				case 'B':    board.pieces[WHITE][BISHOP] |= bitmask; break;
				case 'b':    board.pieces[BLACK][BISHOP] |= bitmask; break;
				case 'R':    board.pieces[WHITE][ROOK] |= bitmask; break;
				case 'r':    board.pieces[BLACK][ROOK] |= bitmask; break;
				case 'K':    board.pieces[WHITE][KING] |= bitmask; break;
				case 'k':    board.pieces[BLACK][KING] |= bitmask; break;
				case 'Q':    board.pieces[WHITE][QUEEN] |= bitmask; break;
				case 'q':    board.pieces[BLACK][QUEEN] |= bitmask; break;
					default:   break;
		}
				++file;
	}

			return board;
}



Board getPositiveRay(Board board, int square, RayDirection dir)
{
	Board attacking = RAY_ATTACK[square][dir];
	Board blocker = attacking & board; //intersection of attack rays and current position function
	//is being called from; we try to find any valid blockers

//eliminate the squares/bits from RAY_ATTACK that are past any blocker
	if(blocker) {
		int blockerSquare = getLSB(blocker);
		attacking ^= RAY_ATTACK[blockerSquare][dir];
	}
	return attacking;
}

//do the same here but with MSB; this is what distinguishes positive vs. negative

Board getNegativeRay(Board board, int square, RayDirection dir)
{
	Board attacking = RAY_ATTACK[square][dir];
	Board blocker = attacking & board;

	if(blocker){
		int blockerSquare = getMSB(blocker);
		attacking ^= RAY_ATTACK[blockerSquare][dir];
	}

	return attacking;
}

Board side_occupation(const Position& position, Colour colour) {
	Board occupied = 0;
		for(int piecetype = PAWN; piecetype < Pieces::NONE; ++piecetype) {
			occupied |= position.pieces[colour][piecetype];
		}
		return occupied;
}

Board total_occupation(const Position& position) {
	Board total = 0;
	for(int i = Colour::WHITE; i <= Colour::BLACK; ++i)
	{
	for(int piecetype = PAWN; piecetype < Pieces::NONE; ++piecetype) {
		total |= position.pieces[i][piecetype];
		}
	}
	return total;
}

bool is_piece_attacked(const Position& position, int square, Colour attacked) {

    assert((attacked == WHITE || attacked == BLACK) && "Parameter for attacked must be WHITE or BLACK");
    assert((square >= 0 && square <= 63) && "Square must be indexed between 0 and 63");

    Colour enemy = (attacked == WHITE) ? BLACK : WHITE;

    if(PAWNS_ATTACK[attacked][square] & position.pieces[enemy][PAWN]) {
    return true;
    }
    if(KNIGHT_ATTACK[square] & position.pieces[enemy][KNIGHT]) {
    return true;
    }
    if(KING_ATTACK[square] & position.pieces[enemy][KING]) {
    return true;
    }
    Board popcount = total_occupation(position);
    if(rookAttacks(popcount, square) & (position.pieces[enemy][ROOK] | position.pieces[enemy][QUEEN])) {
    return true;
    }
    if(bishopAttacks(popcount, square) & (position.pieces[enemy][BISHOP] | position.pieces[enemy][QUEEN])) {
    return true;
    }

  return false;
}

bool is_pinned(const Position& position, int square, Colour colour) {
    //a few sanity checks
//
  Board king = position.pieces[colour][KING];
  assert(king && "BUG: KING MUST EXIST");

  Colour enemy = (colour == WHITE) ? BLACK : WHITE;
  if(!(side_occupation(position, colour) & (1ULL << square))) {
    return false;
  }

  //remove piece from board, and if slider rays intersect then == true
  Board removed = total_occupation(position) & ~(1ULL << square);
  int kingSquare = getLSB(king);

  Board rookLine = rookAttacks(removed, kingSquare) & (position.pieces[enemy][ROOK] |
                            position.pieces[enemy][QUEEN]);
  Board bishopLine = bishopAttacks(removed, kingSquare) & (position.pieces[enemy][BISHOP] |
                            position.pieces[enemy][QUEEN]);
  Board attacking = rookLine | bishopLine;

  return attacking != 0;
}

