#ifndef MISERE_H
#define MISERE_H

#include "BoardGame_Framework.h"
#include <utility>
#include <vector>
#include <array>
#include <memory>
#include <optional>

class misereXO : public bgf::Board<char>
{

public:
    misereXO();

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    bool undo_move(const bgf::Move<char> &move) override;

    bool update_board(const bgf::Move<char> &move) override;

    bool is_win(const bgf::Player<char> &player) const override;

    bool is_lose(const bgf::Player<char> &player) const override;

    bool is_draw(const bgf::Player<char> &player) const override;
};

class misereMinMax : public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const;

public:
    misereMinMax(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class misereUI : public bgf::ConsoleUI<char>
{
public:
    misereUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};

#endif