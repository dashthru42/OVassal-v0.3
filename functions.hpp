#ifndef FUNCTIONS_HPP
#define FUNCTIONS_HPP

#include "position.hpp"
#include <string>

int getLSB(Board board);
int getMSB(std::uint64_t board);

bool isSquareOccupied(Board board, int sqr);

std::string u8Encode(char32_t code);

Position setFEN(std::string_view fen);

std::uint64_t getPositiveRay(Board board, int square, RayDirection dir);
std::uint64_t getNegativeRay(Board board, int square, RayDirection dir);

Board side_occupation(const Position& position, Colour colour);
Board total_occupation(const Position& position);

bool is_piece_attacked(const Position& position, int square, Colour colour);
bool is_pinned(const Position& position, int square, Colour colour);




#endif
