#ifndef MOVES_FUNCTIONS
#define MOVES_FUNCTIONS
#include "bitboard.h"
#include "bitboard.cpp"

bitboard_t occupied(const board_t& board, int color) {
    // this function returns a bitboard showing all occupied squares by a specific colour

    U64 occupied_squres = 0ULL;

    // has to iterate through the loop of all moves and get bitboards of that colour
    for (int i = 0; i < 6; i++)
    {
        occupied_squres |= board.Piece[color][i].bits;
    }
    bitboard_t bitboard {occupied_squres};
    return bitboard;
}

#endif