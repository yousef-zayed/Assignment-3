#include "BoardGame_Framework.h"
#include "diamondXO.h"
#include <iostream>
#include <memory>
#include <string>
#include <limits>
#include <algorithm>
#include <cstdlib>

diamondXO::diamondXO()
    : bgf::Board<char>(5, 5, ' ') {}

std::vector<bgf::Move<char>> diamondXO::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    moves.reserve(25);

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

bool diamondXO::update_board(const bgf::Move<char> &move)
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
        n_moves++;
        return true;
    }
}
bool diamondXO::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};
    int best[4] = {0, 0, 0, 0};

    for (int d = 0; d < 4; d++)
    {
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 5; c++)
            {
                int len = 0;
                int rr = r, cc = c;

                while (in_bounds(rr, cc) && board[rr][cc] == s)
                {
                    len++;
                    rr += dr[d];
                    cc += dc[d];
                }

                if (len > best[d])
                    best[d] = len;
            }
        }
    }

    for (int a = 0; a < 4; a++)
        for (int b = 0; b < 4; b++)
            if (a != b && best[a] >= 4 && best[b] >= 3)
                return true;

    return false;
}

bool diamondXO::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 25 && !is_win(player);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
diamondUI::setup_players()
{
    int choice;

    std::cout << "\n=== Diamond Tic-Tac-Toe ===\n";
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
void diamondUI::display_board_matrix(const std::vector<std::vector<char>> &m) const
{
    const int N = 5;
    std::cout << "\n";
    for (int i = 0; i <= 2 * (N - 1); i++)
    {
        std::cout << std::string(std::abs(4 - i) * 3, ' ');

        for (int r = std::min(4, i); r >= std::max(0, i - 4); r--)
        {
            int c = i - r;

            if (m[r][c] == ' ')
                std::cout << "[" << r << "," << c << "] ";
            else
                std::cout << "[ " << m[r][c] << " ] ";
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}
std::optional<bgf::Move<char>>
diamondUI::get_human_move(const bgf::Player<char> &player)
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
