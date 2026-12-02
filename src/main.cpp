#include <iostream> 
#include <fstream>
#include <string>
#include "bitboard.h"
using namespace std;


int main(int argc, char* argv[]){
    string history_file = "";
    string move_file = "";

    //TO-DO: write errors if reading does not work 
    history_file = argv[2];
    move_file = argv[4];

    board_t board;
    board.initialize(); 

    ifstream in(history_file);
    string move;
    while(getline(in, move)){
        board.make_move(move);
    }
    
    string new_move = board.find_next_move();
    ofstream out(move_file);
    out << new_move;
    
    return 0;   
}