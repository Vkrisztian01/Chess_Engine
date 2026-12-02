#include <string>
#include "bitboard.h"
using namespace std;

//precomputed bitmasks for starting positions to simplify actual code
const U64 START[6][2] = {
    // WHITE                  BLACK
    { 0x000000000000FF00ULL, 0x00FF000000000000ULL }, // PAWN
    { 0x0000000000000042ULL, 0x4200000000000000ULL }, // KNIGHT
    { 0x0000000000000024ULL, 0x2400000000000000ULL }, // BISHOP
    { 0x0000000000000081ULL, 0x8100000000000000ULL }, // ROOK
    { 0x0000000000000008ULL, 0x0800000000000000ULL }, // QUEEN
    { 0x0000000000000010ULL, 0x1000000000000000ULL }, // KING
};


void board_t::initialize(){
    for(int type=0;type<6;type++){
        for(int color=0;color<2;color++){
            Piece[type][color] = START[type][color];
        }
    }

    for(int i=0;i<64;i++){
        mailbox[i] = EMPTY;
        for(int type=0;type<6;type++){
            for(int color=0;color<2;color++){
                if(Piece[type][color] & (1<<i)){
                    mailbox[i] = piece_to_hash(color, type);
                }
            }
        }
    }

}

void board_t::make_move(string move){
    //We assume the move is legal to make 

}