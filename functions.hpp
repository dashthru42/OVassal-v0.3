#ifndef FUNCTIONS_HPP
#define FUNCTIONS_HPP

#include "position.hpp"
#include "move.hpp"
#include <string>

int getLSB(Board board);
int getMSB(std::uint64_t board);

bool isSquareOccupied(Board board, int sqr);

std::string u8Encode(char32_t code);

Position setFEN(std::string_view fen);

Board getPositiveRay(Board board, int square, RayDirection dir);
Board getNegativeRay(Board board, int square, RayDirection dir);

Board side_occupation(const Position& position, Colour colour);
Board total_occupation(const Position& position);

bool is_square_attacked(const Position& position, Board occupation, int square, Colour colour);
bool is_pinned(const Position& position, int square, Colour colour);
bool promo_condition(const Board& mask, Colour side);
bool double_push_condition(const Board& mask, Colour side);

std::string stringifyLegend(const moveKind type);
std::string algebraicNotation(int square);

#endif
