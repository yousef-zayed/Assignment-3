#ifndef DIAMONDXO_H
#define DIAMONDXO_H

#include "BoardGame_Framework.h"
#include <utility>
#include <vector>
#include <array>
#include <memory>
#include <optional>

class diamondXO : public bgf::Board<char>
{
public:
    diamondXO();

    static bool is_playable(int r, int c);

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool update_board(const bgf::Move<char> &move) override;

    bool is_win(const bgf::Player<char> &player) const override;

    bool is_draw(const bgf::Player<char> &player) const override;
};

class diamondUI : public bgf::ConsoleUI<char>
{
public:
    void display_board_matrix(const std::vector<std::vector<char>> &matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};

#endif