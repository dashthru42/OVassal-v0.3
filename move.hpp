#ifndef MOVE_HPP
#define MOVE_HPP

#include "position.hpp"
#include <cassert>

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

    Move moveList[300];
    int count = 0;

    Move& operator[] (int index) {
      return moveList[index];
    }

    const Move& operator[] (int index) const {
      return moveList[index];
    }

};


void addMove(MoveList& list, Move move);
void knight_geomove(const Position& position, MoveList& list, Colour side);
void sliders_geomoves(const Position& position, MoveList& list, Colour side);
void king_geomoves(const Position& position, MoveList& list, Colour side);
void pawn_geomoves(const Position& position, MoveList& list, Colour side);
void castle_kingside(const Position& position, MoveList& list, Colour side);
void castle_queenside(const Position& position, MoveList& list, Colour side);

#endif
