//#include "pawn.h"
using U64 = unsigned long long;

enum { WHITE = 0, BLACK = 1 };
enum { PAWN = 0, KNIGHT = 1, BISHOP = 2, ROOK = 3, QUEEN = 4, KING = 5 };
const int EMPTY = -1;
// we assume type 0-6 are whites, 7-12 are black

struct board_t{
    U64 Piece[6][2]; //Bitboards for each type, Type[PAWN][WHITE] corresponds to white pawns
    int mailbox[64];

    void initialize();
    void make_move(string move);
    string find_next_move();
    //pawn get_piece();
};

int piece_to_hash(int color, int type){
    return color * 6 + type;
}

//pawn hash_to_piece(int h){
//    return h % 6
//}