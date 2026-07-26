#include "attacks.hpp"
#include "position.hpp"
#include "functions.hpp"
#include <iostream>

void printPosition(const Position& position) {
    static const pieceChar symbols[2][6] = {
        {pieceChar::WhitePawn, pieceChar::WhiteKnight, pieceChar::WhiteBishop,
    pieceChar::WhiteRook, pieceChar::WhiteQueen, pieceChar::WhiteKing},
        {pieceChar::BlackPawn, pieceChar::BlackKnight, pieceChar::BlackBishop,
         pieceChar::BlackRook, pieceChar::BlackQueen, pieceChar::BlackKing}
     };

        std::string board_rep[64];
        std::fill(std::begin(board_rep), std::end(board_rep), ".");

        for(int colour = Colour::BLACK; colour > -1 ; --colour) {
            for(int piece = Pieces::PAWN; piece < Pieces::NONE; ++piece){
                Board bitboard = position.pieces[colour][piece];
                std::string p = u8Encode(static_cast<char32_t>(symbols[colour][piece]));
                while(bitboard) {
                    int square = getLSB(bitboard);
                    board_rep[square] = p;
                    bitboard &= bitboard - 1;
                }
            }
        }

        for(int row = 7; row >= 0; --row) {
            std::cout << row + 1 << '\t';
            for(int file = 0; file < 8; ++file) {
                int square = (row * 8) + file;
                std::cout << board_rep[square] << " ";
            }
            std::cout << '\n';
        }
            std::cout << "\n\ta b c d e f g h\n";
}

int main()
{
    initialize_attacks();
    Position game {setFEN(FEN_DEBUG::betterPinDebug)};

    bool statement = is_pinned(game, 50, BLACK);

if(statement) {
  std::cout << "This piece is pinned." << std::endl;
}

if(!statement) {
  std::cout << "This piece is not pinned" << std::endl;
}

    printPosition(game);

    return 0;
}
