#include "numerical_tic_tac_toe.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== numericalBoard ====================

NumericalBoard::NumericalBoard(): bgf::Board<int>(3, 3, BLANK) {}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    // i used this if condtion to Check position
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    // i used this if condtion to  Check if the number is in the range or not 
    if (sym < 1 || sym > 9) {
        return false;
    }

    // Check if number was already used ot not 
    if (used_numbers_[sym]) {
        return false;
    }

    // Determine whose turn it is , 1 means tht player 1 and 2 means the player 2 
    int expected;

    if (last_symbol_ == BLANK || last_symbol_ == 2){
        expected = 1;
    }
    else{
        expected = 2;
    }

    // Determine number parity to check does player 1 play whith odd or not and nither nor 
    int number_symbol = (sym % 2 != 0) ? 1 : 2;

    if (number_symbol != expected) {
        return false;
    }

    // after all of that set the new  number in the board 
    board[x][y] = sym;

    // Update game memory the array that we have formed in the header file 
    used_numbers_[sym] = true;
    last_symbol_ = number_symbol;

    n_moves++;
    return true;
}


bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    if (player.get_symbol() != last_symbol_) {
         return false;
    }

    // this part Check rows and columns
    for (int i = 0; i < 3; ++i) {
        if ( ((board[i][0] + board[i][1] + board[i][2]) == 15) &&
             (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK ) || 
             ((board[0][i] + board[1][i] + board[2][i]) == 15) &&
             (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK )  ) {

            return true;
        }
    }

    // and thsi Check diagonals
    return ((board[0][0] + board[1][1] + board[2][2] == 15 ) &&
            (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK))
        ||
           ((board[0][2] + board[1][1] + board[2][0] == 15 ) &&
            (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK));
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    if (n_moves == 9) {
        bgf::Player<int> odd_player("Odd", 1 , bgf::PlayerType::HUMAN); // NOTE  i have put (bgf::PlayerType::HUMAN) because i found that the function should take 3 parameters not 2  
        bgf::Player<int> even_player("Even", 2 , bgf::PlayerType::HUMAN);

        return !is_win(odd_player) && !is_win(even_player);
    }

    return false;
}

// std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
//     return std::make_unique<NumericalBoardBoard>(*this);
// }

// I HAVE CHAGED IT FROM XO TO BE ABLE TO USE IT IN NUMERICAL TIC TAC TOE
std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {

            if (board[i][j] == BLANK) {

                for (int number = 1; number <= 9; ++number) {

                    if (!used_numbers_[number] &&
                        ((symbol == 1 && number % 2 != 0) ||
                         (symbol == 2 && number % 2 == 0))) {

                        moves.emplace_back(i, j, number);
                    }
                }
            }
        }
    }

    return moves;
}

// ==================== NumericalConsoleUI ====================

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player odd" , 1),
        create_player("Player even" , 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y , number ;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2) and a number (1 to 9): ";

        // NOTE that x and y ar the index of tht board and the number means the value which is from ( 1 to 9 ) as the game want 
        // and i have just modified this while loop to be able for this game by adding new checks 
    while (!(std::cin >> x >> y >> number) || x < 0 || x > 2 || y < 0 || y > 2 || number < 1 || number > 9 || (player.get_symbol() == 1 && number % 2 == 0) ||(player.get_symbol() == 2 && number % 2 != 0)) 
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter valid x, y and an available "
            << (player.get_symbol() == 1 ? "odd" : "even") << " number: "; // this part i have just modified it 
    }

    return bgf::Move<int>(x, y, number);
    
}

void NumericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const
{
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width + 1) << j;
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j)
        {
            std::cout << std::setw(cell_width);

            if (!matrix[i][j]) std::cout << ' ';
            else std::cout << matrix[i][j];

            std::cout << " |";
        }
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    }
    std::cout << std::endl;
}