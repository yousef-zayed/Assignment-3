#include "BoardGame_Framework.h"
#include "inf-XO.h"
#include <iostream>
#include <memory>
#include <string>

infXO::infXO()
    : bgf::Board<char>(3, 3, ' ') {}

std::vector<bgf::Move<char>> infXO::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    moves.reserve(9);

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (board[i][j] == ' ')
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

bool infXO::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != ' ')
    {
        return false;
    }
    else
    {
        board[x][y] = symbol;
        moveHistory.push({x, y});
        n_moves++;
        if (moveHistory.size() > 6)
        {
            std::pair<int, int> oldestMove = moveHistory.front();
            board[oldestMove.first][oldestMove.second] = ' ';
            moveHistory.pop();
        }
        std::cout << "\nMove history:\n";

        std::queue<std::pair<int, int>> temp = moveHistory;

        while (!temp.empty())
        {
            std::cout << "(" << temp.front().first
                      << ", " << temp.front().second << ")\n";

            temp.pop();
        }
        return true;
    }
}
bool infXO::is_win(const bgf::Player<char> &player) const
{
    char symbol = player.get_symbol();
    for (int i = 0; i < 3; i++)
    {
        if (
            (board[i][0] == symbol &&
             board[i][1] == symbol &&
             board[i][2] == symbol) ||
            (board[0][i] == symbol &&
             board[1][i] == symbol &&
             board[2][i] == symbol))
        {
            return true;
        }
    }
    if (
        (board[0][0] == symbol &&
         board[1][1] == symbol &&
         board[2][2] == symbol) ||
        (board[0][2] == symbol &&
         board[1][1] == symbol &&
         board[2][0] == symbol))
    {
        return true;
    }
    return false;
}
bool infXO::is_draw(const bgf::Player<char> &player) const
{
    return false;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
InfXOUI::setup_players()
{
    int choice;

    std::cout << "\n=== Infinity Tic-Tac-Toe ===\n";
    std::cout << "1. Player vs Player\n";
    std::cout << "2. Player vs Computer\n";
    std::cout << "Choose mode: ";

    while (!(std::cin >> choice) || choice < 1 || choice > 2)
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid choice. Choose 1 or 2: ";
    }

    std::string name1, name2;

    std::cout << "Enter Player 1 name: ";
    std::getline(std::cin >> std::ws, name1);

    auto player1 = std::make_shared<bgf::Player<char>>(
        name1, 'X', bgf::PlayerType::HUMAN);

    std::shared_ptr<bgf::Player<char>> player2;

    if (choice == 1)
    {
        std::cout << "Enter Player 2 name: ";
        std::getline(std::cin >> std::ws, name2);

        player2 = std::make_shared<bgf::Player<char>>(
            name2, 'O', bgf::PlayerType::HUMAN);
    }
    else
    {
        player2 = std::make_shared<bgf::RandomPlayer<char>>(
            "Computer", 'O');
    }

    return {player1, player2};
}

std::optional<bgf::Move<char>>
InfXOUI::get_human_move(const bgf::Player<char> &player)
{
    int row, col;

    std::cout << player.get_name()
              << " (" << player.get_symbol()
              << "), enter row and column: ";

    if (!(std::cin >> row >> col))
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        return std::nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}
