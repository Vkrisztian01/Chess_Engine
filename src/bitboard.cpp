#include <string>
#include <cstdlib>
#include <bit>
#include <ctime>
#include "bitboard.h"
using namespace std;

const U64 RANK_1 = 0x00000000000000FFULL; // precomputed bitmask for 1rd rank
const U64 RANK_8 = 0xFF00000000000000ULL; // precomputed bitmask for 8rd rank
const U64 RANK_3 = 0x0000000000FF0000ULL; // precomputed bitmask for 3rd rank
const U64 RANK_6 = 0x0000FF0000000000ULL; // precomputed bitmask for 6th rank
const U64 FILE_A = 0x0101010101010101ULL; // precomputed bitmask for A file
const U64 FILE_H = FILE_A << 7;
const U64 NOT_A_FILE = ~FILE_A;
const U64 NOT_H_FILE = ~FILE_H;

std::map<int, std::string> COLORS = { {0, "WHITE"}, {1, "BLACK"}};
std::map<int, std::string> TYPES = { {0, "PAWN"}, {1, "KNIGHT"}, {2, "BISHOP"}, {3, "ROOK"}, {4, "QUEEN"}, {5, "KING"}};

int index(int row, int column){
    return row*8 + column;
}

std::ostream& operator<<(std::ostream& os, const bitboard_t& bitboard){
    for(int i = 7;i>=0;i--){
        for(int j=0;j<8;j++){
            bool bit = bitboard.bits & (U64(1) << index(i, j));
            os << (int)(bit);
            os << " ";
        }
        os << "\n";
    }
    return os;
}

std::ostream& operator<<(std::ostream& os, const board_t& board){
    bitboard_t all_pieces;
    all_pieces.bits = 0;
    for(int color = 0;color<2;color++){
        for(int type=0;type<6;type++){
            all_pieces.bits |= board.Piece[color][type].bits;
        }
    }
    os << all_pieces;
    return os;
}

void board_t::print_all_bitboards(){
    for(int color = 0;color<2;color++){
        for(int type=0;type<6;type++){
            std::cout<<COLORS[color]<<" "<<TYPES[type]<<":\n";
            std::cout<<Piece[color][type]<<"\n";
        }
    }
}



//precomputed bitmasks for starting positions to simplify actual code
const U64 START[2][6] = {{0x000000000000FF00ULL, 0x0000000000000042ULL, 0x0000000000000024ULL, 
0x0000000000000081ULL, 0x0000000000000008ULL, 0x0000000000000010ULL}, 
{0x00FF000000000000ULL, 0x4200000000000000ULL, 0x2400000000000000ULL, 
 0x8100000000000000ULL,0x0800000000000000ULL, 0x1000000000000000ULL}};

void board_t::initialize(){
    // Reset everything here just in case we call initialize on an already played board.
    occupied[WHITE] = 0;
    occupied[BLACK] = 0;
    castling = WK | WQ | BK | BQ;
    ep_square = -1;
    turn = WHITE;
    move_count = 0;

    for(int type=0;type<6;type++){
        for(int color=0;color<2;color++){
            Piece[color][type].bits = START[color][type];
            occupied[color] |= Piece[color][type].bits;
        }
    }

    for(int i=0;i<64;i++){
        mailbox[i] = make_pair(EMPTY, EMPTY);
        for(int type=0;type<6;type++){
            for(int color=0;color<2;color++){
                if(Piece[color][type].bits & (1ULL<<i)){
                    mailbox[i] = make_pair(color, type);
                }
            }
        }
    }
}

void board_t::remove(int color, int type, int index){
    //if(!valid_piece(color, type) or !valid_index(index)) assert "Invalid"; to finish 
    U64 position = (1ULL << index);
    Piece[color][type].bits &= ~position;
    mailbox[index] = make_pair(EMPTY, EMPTY);
    occupied[color] &= ~position;
}

void board_t::add(int color, int type, int index){
    //if(!valid_piece(color, type) or !valid_index(index)) assert "Invalid"; to finish 
    U64 position = (1ULL << index);
    Piece[color][type].bits |= position;
    mailbox[index] = make_pair(color, type);
    occupied[color] |= position;
}


void board_t::make_move(string move){ /// TO BE IMPLEMENTED ->>> the unmake_move but later when we 
    //For now we assume that the move is legal, but what is new position is not empty or the old one does not have a piece?
    move_count++ ;

    int old_row = (int)move[1] - '1';
    int old_column = (int)(move[0] - 'a');

    int new_row = (int)move[3] - '1';
    int new_column = (int)(move[2] - 'a');

    int index_new = index(new_row, new_column);
    int index_old =  index(old_row, old_column);

    bool target_was_empty = (mailbox[index_new] == make_pair(EMPTY, EMPTY));

    //if we capture during the moves
    if(mailbox[index(new_row, new_column)] != make_pair(EMPTY, EMPTY)){
        pair<int, int> captured = mailbox[index_new];
        remove(captured.first, captured.second, index_new);
    }

    pair<int, int> piece = mailbox[index_old];
    //the move
    if(size(move) == 5){  //if we promote
        int new_type;
        if(move[4] == 'n') new_type = KNIGHT;
        if(move[4] == 'q') new_type = QUEEN;
        if(move[4] == 'r') new_type = ROOK;
        if(move[4] == 'b') new_type = BISHOP;

        add(piece.first, new_type, index_new);
        remove(piece.first, piece.second, index_old);

    }else{ //it we don't promote
        add(piece.first, piece.second, index_new);
        remove(piece.first, piece.second, index_old);
    }

    if(piece.second == KING && abs(new_column - old_column) == 2)
    {
        if(new_column == 6) // CHECK THE KING SIDE
        {
            remove(piece.first, ROOK, index(old_row, 7));
            add(piece.first, ROOK, index(old_row, 5));
        }
        else // CHECK THE QUEEN SIDE
        {
            remove(piece.first, ROOK, index(old_row, 0));
            add(piece.first, ROOK, index(old_row, 3));
        }
    }

    if(piece.second == PAWN && new_column != old_column && target_was_empty)
    {
        remove(1 - piece.first, PAWN, index(old_row, new_column));
    }

    // en_passant rule
    if(piece.second == PAWN && abs(new_row - old_row) == 2) ep_square = index((old_row + new_row) / 2, old_column);
    else ep_square = -1;

    /// kings rule
    for(int square : {index_old, index_new})
    {
        if(square == 4) castling &= ~(WK | WQ);
        if(square == 60) castling &= ~(BK | BQ);
        if(square == 0) castling &= ~(WQ);
        if(square == 56) castling &= ~(BQ);
        if(square == 7) castling &= ~(WK);
        if(square == 63) castling &= ~(BK);
    }
}

/// MAGIC BITBOARDS OPTIMIZATION TO BE IMPLEMENTEDD !!!!
U64 ray_attacks(int square, U64 occ, const int dirs[4][2])
{
    U64 result = 0;
    for(int dir = 0; dir < 4; dir ++)
    {
        int r = square / 8 + dirs[dir][0];
        int c = square % 8 + dirs[dir][1];
        while(r >= 0 && c >= 0 && r < 8 && c < 8)
        {
            U64 bit = 1ULL << index(r, c);
            result |= bit;
            if (occ & bit) break;
            r += dirs[dir][0];
            c += dirs[dir][1];
        }
    }
    return result;
}

bool board_t::is_attacked(int square, int attack_by_color)
{
    U64 all = occupied[WHITE] | occupied[BLACK];

    if(KNIGHT_ATTACKS[square] & Piece[attack_by_color][KNIGHT].bits) return true;
    if(KING_ATTACKS[square] & Piece[attack_by_color][KING].bits) return true;
    if(ray_attacks(square, all, ROOK_DIRS) & (Piece[attack_by_color][ROOK].bits | Piece[attack_by_color][QUEEN].bits)) return true;
    if(ray_attacks(square, all, BISHOP_DIRS) & (Piece[attack_by_color][BISHOP].bits | Piece[attack_by_color][QUEEN].bits)) return true;

    U64 b = 1ULL << square;
    U64 pawn_attacks_squares;
    if(attack_by_color == WHITE) pawn_attacks_squares = (b >> 7 & NOT_A_FILE) | (b >> 9 & NOT_H_FILE);
    else pawn_attacks_squares = (b << 9 & NOT_A_FILE) | (b << 7 & NOT_H_FILE);
    if(pawn_attacks_squares & Piece[attack_by_color][PAWN].bits) return true;

    return false;
}

inline void add_promotions(uint16_t moves[], int& count, int from, int to, int base)
{
    for(int prom = 0; prom < 4; prom ++) moves[count++] = encode(from, to, base + prom);
}

// moves is filled with possible moves, doesn't check for legality
int board_t::generate_moves(uint16_t moves[256]){ 
    int count = 0;
    int us = turn, them = 1 - turn;

    // KNIGHTS MOVES
    U64 knights = Piece[us][KNIGHT].bits;
    while(knights)
    {
        int from = pop_lsb(knights);
        U64 targets = KNIGHT_ATTACKS[from] & ~occupied[turn];
        while(targets)
        {
            int to = pop_lsb(targets);
            int flag = QUIET;
            if(occupied[them] & (1ULL << to)) flag = CAPTURE;
            moves[count++] = encode(from, to, flag);
        }
    }

    // KING MOVES
    U64 king = Piece[us][KING].bits;
    int from = pop_lsb(king);
    U64 targets = KING_ATTACKS[from] & ~occupied[turn];
    while(targets)
    {
        int to = pop_lsb(targets);
        int flag = QUIET;
        if(occupied[them] & (1ULL << to)) flag = CAPTURE;
        moves[count++] = encode(from, to, flag);
    }

    // PAWN MOVES
    U64 pawns = Piece[us][PAWN].bits;
    U64 empty = ~ (occupied[WHITE] | occupied[BLACK]);
    U64 single_push_pawns, double_push_pawns;
    int moved_dir = 0;
    U64 last_rank;
    if(us == WHITE) last_rank = RANK_8;
    else last_rank = RANK_1;

    if(us == WHITE)
    {
        single_push_pawns = (pawns << 8) & empty;
        double_push_pawns = ((single_push_pawns & RANK_3) << 8) & empty;
        moved_dir = 8;
    }
    else
    {
        single_push_pawns = (pawns >> 8) & empty;
        double_push_pawns = ((single_push_pawns & RANK_6) >> 8) & empty;
        moved_dir = -8;
    } 
    
    U64 promotions_push_pawns = single_push_pawns & last_rank;
    single_push_pawns &= ~ last_rank;

    while (single_push_pawns)
    {
        int to = pop_lsb(single_push_pawns);
        from = to - moved_dir;
        moves[count++] = encode(from, to, QUIET);
    }

    while (double_push_pawns)
    {
        int to = pop_lsb(double_push_pawns);
        from = to - moved_dir*2;
        moves[count++] = encode(from, to, DOUBLE_PUSH); 
    }
    
    while(promotions_push_pawns)
    {
        int to = pop_lsb(promotions_push_pawns);
        from = to - moved_dir;
        add_promotions(moves, count, from, to, PROMO_KNIGHT);
    }

    // PAWN CAPTURES
    U64 left_captures, right_captures;
    int left_dir, right_dir;
    if (us == WHITE)
    {
        left_captures = (pawns << 7) & NOT_H_FILE & occupied[them];
        right_captures = (pawns << 9) & NOT_A_FILE & occupied[them];
        left_dir = 7;
        right_dir = 9;
    }
    else
    {
        left_captures = (pawns >> 9) & NOT_H_FILE & occupied[them];
        right_captures = (pawns >> 7) & NOT_A_FILE & occupied[them];
        left_dir = -9;
        right_dir = -7;
    }

    U64 promotions_left_capture  = left_captures & last_rank;
    U64 promotions_right_capture = right_captures & last_rank;
    left_captures  &= ~last_rank;
    right_captures &= ~last_rank;

    while(left_captures)
    {
        int to = pop_lsb(left_captures);
        from = to - left_dir;
        moves[count++] = encode(from, to, CAPTURE);
    }
    while(right_captures)
    {
        int to = pop_lsb(right_captures);
        from = to - right_dir;
        moves[count++] = encode(from, to, CAPTURE);
    }

    while(promotions_left_capture)
    {
        int to = pop_lsb(promotions_left_capture);
        from = to - left_dir;
        add_promotions(moves, count, from, to, PROMO_CAPTURE_KNIGHT);
    }

    while(promotions_right_capture)
    {
        int to = pop_lsb(promotions_right_capture);
        from = to - right_dir;
        add_promotions(moves, count, from, to, PROMO_CAPTURE_KNIGHT);
    }

    // SLIDING PIECES (bishops, rooks, queens)
    U64 all = occupied[WHITE] | occupied[BLACK];
    for(int type = BISHOP; type <= QUEEN; type++)
    {
        U64 pieces = Piece[us][type].bits;
        while(pieces)
        {
            int from = pop_lsb(pieces);
            U64 attacks = 0;
            if(type != ROOK) attacks |= ray_attacks(from, all, BISHOP_DIRS); // bishop, queen
            if(type != BISHOP) attacks |= ray_attacks(from, all, ROOK_DIRS); // rook, queen
            U64 targets = attacks & ~occupied[us];
            while(targets)
            {
                int to = pop_lsb(targets);
                int flag = QUIET;
                if(occupied[them] & (1ULL << to)) flag = CAPTURE;
                moves[count ++] = encode(from, to, flag);
            }
        }
    }

    // CASTLING
    int castling_row_base;
    if (us == WHITE) castling_row_base = 0;
    else castling_row_base = 56;

    int king_side;
    int queen_side;
    if (us == WHITE) 
    {
        king_side = WK;
        queen_side = WQ;
    }
    else
    {
        king_side = BK;
        queen_side = BQ;
    }

    // KING-SIDE CASTLING
    U64 kingside_between_rook = (1ULL << (castling_row_base + 5)) | (1ULL << (castling_row_base + 6));
    if((castling & king_side) && !(all & kingside_between_rook) && !is_attacked(castling_row_base + 4, them) && !is_attacked(castling_row_base + 5, them) && !is_attacked(castling_row_base + 6, them))
    {
        moves[count++] = encode(castling_row_base + 4, castling_row_base + 6, KING_CASTLE);
    }

    // QUEEN-SIDE CASTLING
    U64 queenside_between_rook = (1ULL << (castling_row_base + 1)) | (1ULL << (castling_row_base + 2)) | (1ULL << (castling_row_base + 3));
    if((castling & queen_side) && !(all & queenside_between_rook) && !is_attacked(castling_row_base + 4, them) && !is_attacked(castling_row_base + 3, them) && !is_attacked(castling_row_base + 2, them))
    {
        moves[count++] = encode(castling_row_base + 4, castling_row_base + 2, QUEEN_CASTLE);
    }

    // EN PASSANT
    if (ep_square != -1)
    {
        U64 ep_pawns = Piece[us][PAWN].bits;
        U64 ep_square_bit = (1ULL << ep_square);
        if(us == WHITE)
        {
            ep_pawns &= ((ep_square_bit >> 7) & NOT_A_FILE) | ((ep_square_bit >> 9) & NOT_H_FILE);
        }
        else
        {
            ep_pawns &= ((ep_square_bit << 7) & NOT_H_FILE) | ((ep_square_bit << 9) & NOT_A_FILE);
        }
        while(ep_pawns)
        {
            int from = pop_lsb(ep_pawns);
            moves[count++] = encode(from, ep_square, EP_CAPTURE);
        }
    }
    return count;
}

/// TO BE IMPLEMENTED OPTIMIZATION - PIN AND CHECK MASKS !!!!
/// Checks which moves from all possible are legal
int board_t::generate_legal_moves(uint16_t moves[256])
{
    uint16_t pseudo_legal[256];
    int n = generate_moves(pseudo_legal);
    int count = 0;
    int us = turn, them = 1 - turn;

    for(int i = 0; i < n; i++)
    {
        board_t copy = *this; /// THIS IS THE SLOW METHOD by copyong the board, FAST TO BE IMPLEMENTED!!!!
        copy.make_move(move_to_string(pseudo_legal[i]));
        int king_square = std::countr_zero(copy.Piece[us][KING].bits);
        if(!copy.is_attacked(king_square, them)) moves[count++] = pseudo_legal[i];
    }
    return count;
}

std::string move_to_string(uint16_t m){
    int from = move_from(m), to = move_to(m);
    std::string s;
    s += char('a' + from % 8);
    s += char('1' + from/8);
    s += char('a' + to%8);
    s += char('1' + to/8);

    int flag = move_flag(m);
    if (flag & 8) s += "nbrq" [flag & 3];
    return s;
}

/// TO BE CHANGED LATER WHEN ALL LEGAL MOVES ARE ADDED
bool board_t::legal_move(string move){
    uint16_t moves[256];
    int n = generate_legal_moves(moves);
    for(int i = 0; i < n; i++)
    {
        if(move_to_string(moves[i]) == move) return true;
    }
    return false;
}

/// TO BE FIXED LATER 
std::string board_t::random_move(){
    uint16_t moves[256];
    int n = generate_legal_moves(moves);
    if(n == 0) return "";  // if there are no moves: checkmate or stalemate TO BE FIXEDD
    return move_to_string(moves[rand() % n]);
}

std::string board_t::find_next_move(){
    // we implement a simple Scholar's math it works it works on both sides

    string strat_white[] = {"e2e4", "f1c4", "d1f3", "f3f7", "f7f8" } ;
    string strat_black[] = {"e7e5", "f8c5", "d8f6", "f6f2", "f2f1" } ;

    /*
    For now we dont divise a strategy it, is the hard part

    One thing: we need a function that returns if one particular move is legal or not
    because we will have deterministic strategies such as endgame techniques or openings where
    u dont want to explore all the moves
    
    */
    if(move_count > 9)
    {
        return random_move() ;
    }

    int step = move_count / 2 ;
    
    if(turn == WHITE)
    {
        if(legal_move(strat_white[step]))
        {
            return strat_white[step] ;
        }
        else
        {
            return random_move() ;
        }
    }

    if(turn == BLACK)
    {
        if(legal_move(strat_black[step]))
        {
            return strat_black[step] ;
        }
        else
        {
            return random_move() ;
        }
    }

    /*
    In the end, this will be a very complicated function so we will need to make a separate module for it, for now this is good
    For more sophisticated search we will need:
    (1) we need some function that can give merit to a certain standing
    (2) we need a smooth reversable transition between stages, we need to store the binary value with which we change the different bitboards
    (3) pruning strategies and deterministic algos etc... i will put the deterministic stuff next week after midterms
     
    */

    return random_move(); // TO BE CHANGED obviously, added only to compile
}

