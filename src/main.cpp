#include <iostream> 
#include <fstream>
#include <string>
#include "bitboard.h"
#include<map>


int main(int argc, char* argv[]){
    std::string history_file = "";
    std::string move_file = "";
    //TO-DO: write errors if reading does not work 
    history_file = argv[2];
    move_file = argv[4];

    board_t board;
    board.initialize(); 
    
    std::ifstream in(history_file);
    std::string move;
    while(getline(in, move)){
        board.make_move(move);
        board.turn = (board.turn + 1) % 2;
    }

    std::cout<<"Starting position:\n"<<board<<'\n';

    std::string new_move = board.find_next_move();
    std::ofstream out(move_file);
     out << new_move;

    std::cout<<"New move: "<< new_move<<"\n";
    board.make_move(new_move);
    std::cout<<board<<'\n';

    return 0;   
}