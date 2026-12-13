#include "Four-in-a-row.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== Four_row_Board ====================

Four_row_Board::Four_row_Board()
    : bgf::Board<char>(6, 7, BLANK) {
}

bool Four_row_Board::update_board(const bgf::Move<char>& move) {
    int y = move.get_y();
    char sym = move.get_symbol();

    if (y < 0 || y >= columns) {
        return false;
    }

    for(int x=5 ; x>=0 ; x--){
        if(board[x][y] == BLANK ){

            board[x][y] = sym;
            ++n_moves;
            return true;
        }
    }
    
   return false ;
}

bool Four_row_Board::undo_move(const bgf::Move<char>& move) {
    int y = move.get_y();

    if (y < 0 || y >= columns) {
        return false;
    }


    for ( int x=0 ; x<6 ; x++){
        if (board[x][y] != BLANK) {

            board[x][y] = BLANK ;
            --n_moves;
            return true;
        }
    }

    return false;

   
}

bool Four_row_Board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for(int k=0 ; k<6 ; k++){
        int cnt = 0 ;
        for(int i=0 ; i < 7 ; i++){
                if (board[k][i] == s){
                    cnt ++;
                }
                else{
                    cnt = 0 ;
                }
                if(cnt == 4){
                    return true ;
                }
        }
    }

    
    for(int k=0 ; k<7 ; k++){
        int cnt2 = 0 ;
        for(int i=0 ; i < 6 ; i++){
                if (board[i][k] == s){
                    cnt2 ++;
                }
                else{
                    cnt2 = 0 ;
                }
                if(cnt2 == 4){
                    return true ;
                }
        }
    }

   
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {

            int cnt3 = 0;
            for (int k = 0; k < 4; k++) {
                if ( in_bounds(i + k ,j + k) && board[i + k][j + k] == s ) {
                    cnt3++;
                }
                else {
                    break;
                }
            }

            if (cnt3 == 4) return true;
        }
        
    }

    
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {

            int cnt4 = 0;
            for (int k = 0; k < 4; k++) {
                if ( in_bounds(i + k ,j - k) && board[i + k][j - k] == s ) {
                    cnt4++;
                }
                else {
                    break;
                }
            }

            if (cnt4 == 4) return true;
        }
        
    }

    return false ;

    
}

bool Four_row_Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> Four_row_Board::clone() const {
    return std::make_unique<Four_row_Board>(*this);
}

std::vector<bgf::Move<char>> Four_row_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(42 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[0][j] == BLANK) {
                moves.emplace_back(0, j, symbol);
            }
        }
    }
    return moves;
}


// ==================== Four_row_ConsoleUI ====================

Four_row_ConsoleUI::Four_row_ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Four_row_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> Four_row_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter y (FROM 0 to 6): ";

    while (!(std::cin >> y) || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Row must be 0-5 and column must be 0-6: ";
    }

    return bgf::Move<char>(0 , y , player.get_symbol()) ;
}




