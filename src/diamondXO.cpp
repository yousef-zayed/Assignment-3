#include "BoardGame_Framework.h"
#include "diamondXO.h"
#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <limits>
#include <algorithm>
#include <cstdlib>

diamondXO::diamondXO()
    : bgf::Board<char>(7, 7, ' ') {}

bool diamondXO::is_playable(int r, int c)
{
    return r >= 0 && r < 7 && c >= 0 && c < 7 &&
           std::abs(r - 3) + std::abs(c - 3) <= 3;
}

std::vector<bgf::Move<char>> diamondXO::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25);

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (is_playable(i, j) && board[i][j] == ' ')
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

    if (!is_playable(x, y) || board[x][y] != ' ')
    {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool diamondXO::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};
    int best[4] = {0, 0, 0, 0};

    for (int d = 0; d < 4; d++)
    {
        for (int r = 0; r < 7; r++)
        {
            for (int c = 0; c < 7; c++)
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

    std::cout << "\n==============================\n";
    std::cout << "     DIAMOND TIC-TAC-TOE\n";
    std::cout << "==============================\n\n";
    std::cout << "  1. Player vs Player\n";
    std::cout << "  2. Player vs Computer\n\n";
    std::cout << "Choose mode (1-2): ";

    while (!(std::cin >> choice) || choice < 1 || choice > 2)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Invalid choice. Enter 1 or 2: ";
    }

    std::string name1, name2;

    std::cout << "\nPlayer 1 name (X): ";
    std::getline(std::cin >> std::ws, name1);

    auto player1 = std::make_shared<bgf::Player<char>>(
        name1, 'X', bgf::PlayerType::HUMAN);

    std::shared_ptr<bgf::Player<char>> player2;

    if (choice == 1)
    {
        std::cout << "Player 2 name (O): ";
        std::getline(std::cin >> std::ws, name2);

        player2 = std::make_shared<bgf::Player<char>>(
            name2, 'O', bgf::PlayerType::HUMAN);
    }
    else
    {
        player2 = std::make_shared<bgf::RandomPlayer<char>>(
            "Computer", 'O');
    }

    std::cout << "\nLet the game begin!\n";
    return {player1, player2};
}

void diamondUI::display_board_matrix(const std::vector<std::vector<char>> &m) const
{
    const int N = 7;

    auto off = [](int r)
    { return std::abs(3 - r); };

    auto border = [&](int o)
    {
        std::cout << "   " << std::string(4 * o, ' ')
                  << std::string(4 * (N - 2 * o) + 1, '-') << "\n";
    };

    std::cout << "\n   ";
    for (int c = 0; c < N; c++)
        std::cout << "  " << c << " ";
    std::cout << "\n";

    for (int r = 0; r < N; r++)
    {
        int o = off(r);
        border(r == 0 ? o : std::min(o, off(r - 1)));

        std::cout << std::setw(2) << r << " " << std::string(4 * o, ' ');
        for (int c = o; c <= N - 1 - o; c++)
            std::cout << "| " << m[r][c] << " ";
        std::cout << "|\n";
    }
    border(off(N - 1));

    std::cout << "\n  Type: row col\n\n";
}

std::optional<bgf::Move<char>>
diamondUI::get_human_move(const bgf::Player<char> &player)
{
    int row, col;

    std::cout << player.get_name()
              << " (" << player.get_symbol() << ") > ";

    if (!(std::cin >> row >> col))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Please enter two numbers, like: 3 3\n";
        return std::nullopt;
    }

    if (row < 0 || row > 6 || col < 0 || col > 6)
    {
        std::cout << "  Row and column must be between 0 and 6.\n";
        return std::nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}