#include <iostream> 
#include <fstream>
#include <string>
#include "bitboard.h"
#include<map>

std::map<int, std::string> c = { {0, "WHITE"}, {1, "BLACK"}};
std::map<int, std::string> t= { {0, "PAWN"}, {1, "KNIGHT"}, {2, "BISHOP"}, {3, "ROOK"}, {4, "QUEEN"}, {5, "KING"}};

int main(int argc, char* argv[]){
    std::string history_file = "";
    std::string move_file = "";
    //TO-DO: write errors if reading does not work 
    history_file = argv[2];
    move_file = argv[4];

    board_t board;
    board.initialize(); 
    for(int color = 0;color<2;color++){
        for(int type=0;type<6;type++){
            std::cout<<c[color]<<" "<<t[type]<<":\n";
            std::cout<<board.Piece[color][type].bits;
        }
    }
    std::cout<<board<<'\n';
    

    std::ifstream in(history_file);
    std::string move;
    while(getline(in, move)){
        board.make_move(move);
        board.turn = (board.turn + 1) % 2;
    }
    
    std::string new_move = board.find_next_move();
    std::cout<<new_move<<" "<<move_file<<"\n";
    std::ofstream out(move_file);
    out << new_move;
    
    return 0;   
}