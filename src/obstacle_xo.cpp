#include "obstacle_xo.h"
#include <iostream>
#include <random>
#include <limits>

// ==================== ObstacleXOBoard ====================

ObstacleXOBoard::ObstacleXOBoard() : bgf::Board<char>(6, 6, BLANK) {}

bool ObstacleXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    if (sym == '#') return true;

    if (turn)
    {
        for (int i = 0; i < 2; ++i)
        {
            std::vector<bgf::Move<char>> valid = get_valid_moves('#');

            if (valid.empty())
                break;

            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<int> dist(0, valid.size() - 1);

            update_board(valid[dist(gen)]);
        }
    }

    turn = 1 - turn;

    return true;
}

bool ObstacleXOBoard::is_win(const bgf::Player<char>& player) const 
{
    char s = player.get_symbol();

    for (int i = 0; i < 6; i++) 
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s && board[i][j + 3] == s) 
                return true;

            if (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s && board[j + 3][i] == s)
                return true;
        }
    }

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s && board[i + 3][j + 3] == s)
                return true;

            if (board[i][columns - j - 1] == s && board[i + 1][columns - j - 2] == s && 
                board[i + 2][columns - j -3] == s && board[i + 3][columns - j - 4] == s)
                return true;
        }
    }

    return false;
}

bool ObstacleXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 36 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> ObstacleXOBoard::clone() const {
    return std::make_unique<ObstacleXOBoard>(*this);
}

std::vector<bgf::Move<char>> ObstacleXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(36 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}


// ==================== ObstacleXOConsoleUI ====================

ObstacleXOConsoleUI::ObstacleXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstacleXOConsoleUI::setup_players() 
{
    int choice;

    std::cout << "\n=== Infinity Tic-Tac-Toe ===\n"
        << "[1] Player vs Player\n" 
        << "[2] Player vs Computer\n" 
        << "[3] Computer vs Player\n"
        << "[4] Computer vs Computer\n\n" 
        << "Choose mode: ";

    while (!(std::cin >> choice) || choice < 1 || choice > 4)
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid choice. \nChoose 1, 2, or 3: ";
    }

    std::string name1, name2;

    if (choice != 4)
    {
        std::cout << "Enter Player 1 name: ";
        std::getline(std::cin >> std::ws, name1);
    }

    std::shared_ptr<bgf::Player<char>> player1, player2;

    if (choice == 1)
    {
        std::cout << "Enter Player 2 name: ";
        std::getline(std::cin >> std::ws, name2);

        player1 = std::make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
        player2 = std::make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    }
    else if (choice == 2)
    {
        player1 = std::make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
        player2 = std::make_shared<bgf::RandomPlayer<char>>("Computer", 'O');
    }
    else if (choice == 3)
    {
        player1 = std::make_shared<bgf::RandomPlayer<char>>("Computer", 'X');
        player2 = std::make_shared<bgf::Player<char>>(name1, 'O', bgf::PlayerType::HUMAN);
    }
    {
        player1 = std::make_shared<bgf::RandomPlayer<char>>("bot1", 'X');
        player2 = std::make_shared<bgf::RandomPlayer<char>>("bot2", 'O');
    }

    return {player1, player2};
}

std::optional<bgf::Move<char>> ObstacleXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 5): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 5: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
