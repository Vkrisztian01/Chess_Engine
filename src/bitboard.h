#ifndef BITBOARDS
#define BITBOARDS
//#include "pawn.h"
#include <utility>
#include <string>
#include<iostream>
using U64 = unsigned long long;

std::map<int, std::string> COLORS = { {0, "WHITE"}, {1, "BLACK"}};
std::map<int, std::string> TYPES = { {0, "PAWN"}, {1, "KNIGHT"}, {2, "BISHOP"}, {3, "ROOK"}, {4, "QUEEN"}, {5, "KING"}};


enum { WHITE = 0, BLACK = 1 };
enum { PAWN = 0, KNIGHT = 1, BISHOP = 2, ROOK = 3, QUEEN = 4, KING = 5 };
const int EMPTY = -1;
// we assume type 0-6 are whites, 7-12 are black

struct bitboard_t{
    U64 bits;
};

std::ostream& operator<<(std::ostream& os, const bitboard_t& bits);

struct board_t{
    bitboard_t Piece[2][6]; //Bitboards for each type, Type[PAWN][WHITE] corresponds to white pawns
    int mailbox[64];
    int turn = 0;


    void initialize();
    void make_move(std::string move);
    std::string find_next_move();
    void remove(int color, int type, int index);
    void add(int color, int type, int index);
    //pawn get_piece();
    void print_all_bitboards();
};

std::ostream& operator<<(std::ostream& os, const board_t& board);

//perhaps we can change it to a pawn struct with color and type 
int piece_to_index(int color, int type);
std::pair<int,int> index_to_piece(int hash);
int index(int row, int column);

#endif