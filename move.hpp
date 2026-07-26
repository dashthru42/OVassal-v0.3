#ifndef MOVE_HPP
#define MOVE_HPP

#include "position.hpp"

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
    moveKind legend = QUIET;

};

struct MoveList {

    static Move moveList[300];
    static int count;

};

bool is_legal(const Position& position, Move* move);
void make_move(Position& position, Move* move);
void addMoveList(Move move);
void generate_knight_moves(const Position& position, MoveList* list);
void generate_king_move(const Position& position, MoveList* list);



#endif
