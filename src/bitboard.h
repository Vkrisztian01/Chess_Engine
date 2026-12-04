#ifndef BITBOARDS
#define BITBOARDS
//#include "pawn.h"
#include "precomputed_attack_tables.h"
#include <utility>
#include <string>
#include<iostream>
#include<map>
#include <cstdint>
#include <bit>
using U64 = unsigned long long;


enum { WHITE = 0, BLACK = 1 };
enum { PAWN = 0, KNIGHT = 1, BISHOP = 2, ROOK = 3, QUEEN = 4, KING = 5 };
enum { WK = 1, WQ = 2, BK = 4, BQ = 8 };
enum { QUIET = 0, DOUBLE_PUSH = 1, KING_CASTLE = 2, QUEEN_CASTLE = 3, CAPTURE = 4, EP_CAPTURE = 5,
       PROMO_KNIGHT = 8, PROMO_BISHOP = 9, PROMO_ROOK = 10, PROMO_QUEEN = 11,
       PROMO_CAPTURE_KNIGHT = 12, PROMO_CAPTURE_BISHOP = 13, PROMO_CAPTURE_ROOK = 14, PROMO_CAPTURE_QUEEN = 15 };

inline constexpr int ROOK_DIRS[4][2]   = {{1,0},{-1,0},{0,1},{0,-1}};
inline constexpr int BISHOP_DIRS[4][2] = {{1,1},{1,-1},{-1,1},{-1,-1}};
U64 ray_attacks(int square, U64 occ, const int dirs[4][2]);

/// Encoding and Decoding of moves in 16-bit int (from/to/flag)
inline uint16_t encode(int from, int to, int flag) { return from | (to << 6) | (flag << 12); } // encodes to-from-flag in a 16-bit int
inline int move_from(uint16_t m) { return m & 63; } // returns the from
inline int move_to(uint16_t m)   { return (m >> 6) & 63; } // returns the to
inline int move_flag(uint16_t m) { return m >> 12; } // returns the flag
inline int pop_lsb(U64& b) { // deletes the lowest set bit
    int lowest_bit_index = std::countr_zero(b);
    b &= b - 1;
    return lowest_bit_index;
}
std::string move_to_string(uint16_t m);

const int EMPTY = -1;

//Bitboard type provides bits and cout method to print it fast
struct bitboard_t{
    U64 bits;
};
std::ostream& operator<<(std::ostream& os, const bitboard_t& bits);


struct board_t{
    bitboard_t Piece[2][6]; //Piece[WHITE][PAWN] corresponds to white pawns
    std::pair<int, int> mailbox[64]; //mailbox[0] corresponds to piece in left bottom corner. 
    int turn = WHITE; // black or white turn 
    int move_count = 0 ;

    U64 occupied[2] = {0, 0}; // occupied squares by WHITE/BLACK pieces
    int castling = WK | WQ | BK | BQ;
    int ep_square = -1; // en passant rule, EX: e3 if e2e4, -1 = no en passant


    void initialize(); //start position
    void make_move(std::string move); //execute a move in form eg. "e2e4"
    std::string find_next_move(); //to implement: find all legal moves for each piece + strategies which to choose
    std::string random_move() ; // this is a helper function for next move, it yields random moves, complex strategies are out scope for now
    bool legal_move(std:: string move) ; // this function lets us know if a particular move is legal  
    void remove(int color, int type, int index); //remove a piece of color and type from position at index (0-63)
    void add(int color, int type, int index); //remove a piece of color and type from position at index (0-63)
    void print_all_bitboards();
    int generate_moves(uint16_t moves[256]); // fills the moves and returns how many
    int generate_legal_moves(uint16_t moves[256]);   // only fully legal moves
    bool is_attacked(int square, int attack_by_color);   // TRUE if attack_by_color attacks square
};
std::ostream& operator<<(std::ostream& os, const board_t& board);

int index(int row, int column); //change from row and column to 0-63

#endif