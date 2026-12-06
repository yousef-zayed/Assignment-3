#include "BoardGame_Framework.h"
#include "inf-XO.h"

XOBoard::XOBoard()
    : bgf::Board<char>(3, 3, ' ') {}

std::vector<bgf::Move<char>> XOBoard::get_valid_moves(char symbol) const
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

bool XOBoard::update_board(const bgf::Move<char> &move)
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
        return true;
    }
}
bool XOBoard::is_win(const bgf::Player<char> &player) const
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
bool XOBoard::is_draw(const bgf::Player<char> &player) const
{
    return false;
}
