#include "BoardGame_Framework.h"
#include "misere.h"
#include <iostream>
#include <memory>
#include <string>
#include <limits>
#include <algorithm>

misereXO::misereXO()
    : bgf::Board<char>(3, 3, ' ') {}

std::vector<bgf::Move<char>> misereXO::get_valid_moves(char symbol) const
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

bool misereXO::update_board(const bgf::Move<char> &move)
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
bool misereXO::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ')
    {
        return false;
    }

    board[x][y] = ' ';
    --n_moves;
    return true;
}
bool misereXO::is_lose(const bgf::Player<char> &player) const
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
bool misereXO::is_win(const bgf::Player<char> &player) const
{
    return false;
}
bool misereXO::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 9 && !is_lose(player);
}

std::unique_ptr<bgf::Board<char>> misereXO::clone() const
{
    return std::make_unique<misereXO>(*this);
}

misereMinMax::misereMinMax(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

char misereMinMax::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

int misereMinMax::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const
{
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_lose(opp_probe))
        return 10 - depth;
    if (sim_board.is_lose(self_probe))
        return depth - 10;
    if (sim_board.is_draw(self_probe))
        return 0;

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();
        for (const auto &move : sim_board.get_valid_moves(this->symbol))
        {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();
        for (const auto &move : sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> misereMinMax::choose_move()
{
    const bgf::Board<char> *board = this->get_board_ptr();
    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto &move : candidates)
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
misereUI::setup_players()
{
    int choice;

    std::cout << "\n=== Misere Tic-Tac-Toe ===\n";
    std::cout << "1. Player vs Player\n";
    std::cout << "2. Player vs Computer\n";
    std::cout << "3. Player vs AI\n";
    std::cout << "Choose mode: ";

    while (!(std::cin >> choice) || choice < 1 || choice > 3)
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
    else if (choice == 2)
    {
        player2 = std::make_shared<bgf::RandomPlayer<char>>(
            "Computer", 'O');
    }
    else
    {
        player2 = std::make_shared<misereMinMax>(
            "AI", 'O');
    }

    return {player1, player2};
}

std::optional<bgf::Move<char>>
misereUI::get_human_move(const bgf::Player<char> &player)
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
