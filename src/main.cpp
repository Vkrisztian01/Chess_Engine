#include <iostream> 
#include <fstream>
#include <string>
#include "bitboard.h"
#include<map>
#include <cstdlib>
#include <ctime>


int main(int argc, char* argv[]){
    srand(time(0)); /// so it picks different random numbers for random_moves
    std::string history_file = "";
    std::string move_file = "";
    //TO-DO: raise error if files do not exist
    history_file = argv[2];
    move_file = argv[4];

    //We initialize board to be at the starting position
    board_t board;
    board.initialize(); 

    //We perform given moves
    std::ifstream in(history_file);
    std::string move;
    while(getline(in, move)){
        board.make_move(move);
        board.turn = (board.turn + 1) % 2;
    }

    std::cout<<"Starting position:\n"<<board<<'\n';

    /// TESTINGGGG
    /*
    uint16_t moves[256];
    int n = board.generate_legal_moves(moves);
    std::cout << n << " moves\n";
    for(int i = 0; i < n; i++)
        std::cout << move_to_string(moves[i]) << " flag=" << move_flag(moves[i]) << "\n";

    std::cout << "castling=" << board.castling << " ep=" << board.ep_square << "\n";
    */
    /// TESTINGGG END

    //We find a new move
    std::string new_move = board.find_next_move();
    std::ofstream out(move_file);
     out << new_move;

    std::cout<<"New move: "<< new_move<<"\n";
    if(!new_move.empty()) board.make_move(new_move);
    /// board.make_move(new_move);
    std::cout<<board<<'\n';


    return 0;   
}