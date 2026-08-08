#ifndef DEBUG_TOOLS_H
#define DEBUG_TOOLS_H

#include "move.hpp"
#include "functions.hpp"
#include <format>
#include <iostream>

namespace FEN_DEBUG {
	 constexpr std::string_view kiwipete = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";
	 constexpr std::string_view enPaCas = "r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1";
	 constexpr std::string_view deep6 = "8/P1k5/K7/8/8/8/8/8 w - - 0 1";
   constexpr std::string_view start_pos = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
   constexpr std::string_view pinDebug = "8/2r3b1/8/2P1P3/8/2K1N2q/8/8 w - - 0 1";
   constexpr std::string_view betterPinDebug = "1k6/2r3b1/3Q4/2P1P3/8/2K1N2q/8/8 w - - 0 1";
   constexpr std::string_view kingOneMove = "6k1/5qpp/8/p7/8/Q1K5/7r/8 w - - 0 1";
   constexpr std::string_view pawnsAndPromotions = "5kq1/1p2pP2/3p4/8/8/3PP3/2P1P1p1/2K4Q w - - 0 1";
   constexpr std::string_view blockedDoublePush = "8/8/8/8/1nB5/4nK2/1PP1PP2/8 w - - 0 1";
   constexpr std::string_view impossiblePawns = "P5p1/8/2N5/8/6Q1/8/2kP4/4p3 w - - 0 1";
};

void print_moveTable(const MoveList& movelist);

#endif
