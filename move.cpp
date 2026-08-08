#include "move.hpp"
#include "functions.hpp"
#include "attacks.hpp"
#include "position.hpp"
#include <array>

void addMove(MoveList& list, Move move) {
  assert(list.count < 300 && "The move list has reached its capacity");
  list[list.count] = move;
  list.count++;
}

void knight_geomove(const Position& position, MoveList& list, Colour side) {

    const Board friendly = (side == 0) ? side_occupation(position, WHITE) :
    side_occupation(position, BLACK);
    const Board enemy = (side == 0) ? side_occupation(position, BLACK)
    : side_occupation(position, WHITE);
    Board board = position.pieces[side][KNIGHT];

    while(board) {
      Move move;
      move.from = getLSB(board);
      Board movesTo = KNIGHT_ATTACK[move.from] & ~(friendly);
        while(movesTo) {
        move.to = getLSB(movesTo);
        move.legend = ((1ULL << move.to) & enemy) ? moveKind::CAPTURE : moveKind::QUIET;
        addMove(list, move);
        movesTo &= movesTo - 1;
      }
      board &= board - 1;
  }
}

void sliders_geomoves(const Position &position, MoveList &list, Colour side) {
  Board occupation = total_occupation(position);

  struct Sliders {Pieces piece; Board (*attack) (Board, int); };
  constexpr std::array slides{ Sliders{BISHOP, bishopAttacks},
    Sliders{ROOK, rookAttacks},
    Sliders{QUEEN, queenAttacks},
  };

    Board friendly = side_occupation(position, side);
    Board enemy = side_occupation(position, Colour(side ^ 1));

    for(const auto& [piece, attack] : slides) {
     Board movers = position.pieces[side][piece];
        while(movers) {
        const int move_from = getLSB(movers);
        Board moves_to = attack(occupation, move_from) & ~(friendly);
          while(moves_to) {
          const int move = getLSB(moves_to);
          addMove(list, Move{move_from, move, ((1ULL << move) & enemy) ? CAPTURE : QUIET});
          moves_to &= moves_to - 1;
          }
      movers &= movers - 1;
    }
  }
}


void king_geomoves(const Position& position, MoveList& list, Colour side) {

    Board friendly = side_occupation(position, side);
    Board enemy = side_occupation(position, Colour(side ^ 1));

      Board king = position.pieces[side][KING];
      Board newOcc = total_occupation(position) & ~(king);
      const int move_from = getLSB(king);
      Board moves_to = KING_ATTACK[move_from] & ~(friendly);
      while(moves_to) {
        const int candidate_move = getLSB(moves_to);
        if(!is_square_attacked(position, newOcc, candidate_move, side)) {
          addMove(list, Move{move_from, candidate_move, ((1ULL << candidate_move) & enemy) ? CAPTURE : QUIET});
      }
      moves_to &= moves_to - 1;
  }
}

void pawn_geomoves(const Position& position, MoveList& list, Colour side) {

  Board enemy = side_occupation(position, Colour(side ^ 1));

  Board pawns = position.pieces[side][PAWN];
  //cycle through all the pawns in friendly side individually
  while(pawns) {
      const int thisPawn_from = getLSB(pawns);

      assert((thisPawn_from > 7 && thisPawn_from < 56) && "It is illegal for pawns to reside in Rank 1 or 8");

      Board thisPawn_attacks = PAWNS_ATTACK[side][thisPawn_from] & enemy;
      Board enPassant_mask = 0;

      if(position.enPassantSquare != -1) {
        enPassant_mask = PAWNS_ATTACK[side][thisPawn_from] & (1ULL << position.enPassantSquare);
        if(enPassant_mask) {
          addMove(list, Move{thisPawn_from, position.enPassantSquare, EN_PASSANT});
        }
      }

      //pawn attack moves: captures and capture promotions
      while(thisPawn_attacks) {
          const int newSquare = getLSB(thisPawn_attacks);
          const Board mask = 1ULL << newSquare;
            if(promo_condition(mask, side)) {
            constexpr std::array<moveKind, 4> cap_promos = {
              moveKind{KNIGHTPROMO_CAPTURE},
              moveKind{ROOKPROMO_CAPTURE},
              moveKind{BISHOPPROMO_CAPTURE},
              moveKind{QUEENPROMO_CAPTURE},
            };
            for(const auto& type : cap_promos) {
              addMove(list, Move{thisPawn_from, newSquare, type});
            }
            thisPawn_attacks &= thisPawn_attacks - 1;
            continue;
          }
            else {
            addMove(list, Move{thisPawn_from, newSquare, CAPTURE});
            thisPawn_attacks &= thisPawn_attacks - 1;
            continue;
            }
          }

        Board single_push_mask = (side == WHITE) ? (1ULL << (thisPawn_from + 8)) : (1ULL << (thisPawn_from - 8));
        Board s_push_destination = single_push_mask & ~(total_occupation(position));

        if(s_push_destination != 0) {
          //if we have a single push: check whether it promotes, whether it can double push
          if(promo_condition(s_push_destination, side)) {
             constexpr std::array<moveKind, 4> non_cap_promos = {
              moveKind{KNIGHTPROMO},
              moveKind{ROOKPROMO},
              moveKind{BISHOPPROMO},
              moveKind{QUEENPROMO},
            };
             for(const auto& type : non_cap_promos) {
               addMove(list, Move{thisPawn_from, (side == WHITE) ? thisPawn_from + 8 : thisPawn_from - 8, type});
             }
             pawns &= pawns - 1;
             continue;
          }

          addMove(list, Move{thisPawn_from, (side == WHITE) ? thisPawn_from + 8 : thisPawn_from - 8, QUIET});

          if (double_push_condition((1ULL << thisPawn_from), side)) {
            //first we see if the pawn is in the starting rank, then we see if double_push destination isn't occupied
            Board double_push = (side == WHITE) ? (1ULL << (thisPawn_from + 16)) : (1ULL << (thisPawn_from - 16));
            Board double_push_square = double_push & ~(total_occupation(position));

            //if it is not occupied we record it along with the single push
            if(double_push_square) {
              //if success we add both single and double push
            addMove(list, Move{thisPawn_from, (side == WHITE) ? thisPawn_from + 16 : thisPawn_from - 16, DOUBLE_PAWNPUSH});
            pawns &= pawns - 1;
            continue;
            }
          }
           pawns &= pawns - 1;
           continue;
          }
        //if no moves at all
        else {
            pawns &= pawns - 1;
            continue;
            }
        }
}
