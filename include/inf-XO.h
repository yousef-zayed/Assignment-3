#ifndef INF_XO_H
#define INF_XO_H

#include "BoardGame_Framework.h"
#include <queue>
#include <utility>
#include <vector>

class XOBoard : public bgf::Board<char>
{
private:
    std::queue<std::pair<int, int>> moveHistory;

public:
    XOBoard();

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const;

    bool update_board(const bgf::Move<char> &move) override;

    bool is_win(const bgf::Player<char> &player) const override;

    bool is_draw(const bgf::Player<char> &player) const override;
};

#endif
